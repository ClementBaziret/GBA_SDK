//! Font assets: everything needed to convert a font image into C.

use std::collections::BTreeMap;
use std::path::{Path, PathBuf};

use serde::Deserialize;

/// One font to convert, built from the CLI flags or from assets.toml.
#[derive(Debug)]
pub struct Font {
    /// name of the C variable (section name in the TOML, file name otherwise)
    pub name: String,
    /// PNG image containing the glyph grid
    pub path: PathBuf,
    /// glyph size in pixels
    pub width: u32,
    pub height: u32,
    /// size of the grid lines (red) between glyphs, in pixels
    pub margin: u32,
    /// baseline: number of pixels above the "line" letters are written on
    pub line_height: u32,
    pub proportional: bool,
    /// [first, last] character codes covered by the image
    pub range: [u32; 2],
}

/// One `[section]` of assets.toml, as written in the file.
/// Every field is mandatory, a missing one makes the parsing fail.
#[derive(Deserialize)]
struct AssetEntry {
    path: String,
    kind: String,
    glyph_width: u32,
    glyph_height: u32,
    glyph_margin: u32,
    line_height: u32,
    proportional: bool,
    range: [u32; 2],
}

/// Reads assets.toml and returns the fonts it describes (sorted by name).
/// Image paths are relative to the TOML file.
pub fn read_config(config: &Path) -> Vec<Font> {
    let text = std::fs::read_to_string(config).expect("cannot read the config file");
    let entries: BTreeMap<String, AssetEntry> =
        toml::from_str(&text).unwrap_or_else(|err| panic!("invalid config file: {err}"));
    let dir = config.parent().unwrap();

    let mut fonts = Vec::new();
    for (name, entry) in entries {
        if entry.kind != "font" {
            eprintln!("{name}: kind '{}' is not supported, skipped", entry.kind);
            continue;
        }

        fonts.push(Font {
            name,
            path: dir.join(entry.path),
            width: entry.glyph_width,
            height: entry.glyph_height,
            margin: entry.glyph_margin,
            line_height: entry.line_height,
            proportional: entry.proportional,
            range: entry.range,
        });
    }
    fonts
}

/// Prints the font information.
pub fn print(font: &Font) {
    println!("{}:", font.name);
    println!("  path: {}", font.path.display());
    println!("  glyph: {}x{}", font.width, font.height);
    println!("  margin: {}", font.margin);
    println!("  line height: {}", font.line_height);
    println!("  proportional: {}", font.proportional);
    println!("  range: {}..{}", font.range[0], font.range[1]);
}

/// PNG image decoded in memory.
struct Image {
    width: u32,
    height: u32,
    /// bytes per row
    stride: usize,
    /// bytes per pixel (1 = gray, 2 = gray + alpha, 3 = RGB, 4 = RGBA)
    samples: usize,
    pixels: Vec<u8>,
}

impl Image {
    fn load(path: &Path) -> Image {
        let file = std::fs::File::open(path).expect("cannot open the font image");
        let mut decoder = png::Decoder::new(std::io::BufReader::new(file));
        // always 8 bits per channel, no palette
        decoder.set_transformations(png::Transformations::normalize_to_color8());
        let mut reader = decoder.read_info().expect("invalid PNG file");
        let mut pixels = vec![0; reader.output_buffer_size().unwrap()];
        let info = reader.next_frame(&mut pixels).expect("invalid PNG file");

        Image {
            width: info.width,
            height: info.height,
            stride: info.line_size,
            samples: info.color_type.samples(),
            pixels,
        }
    }

    /// Returns if a pixel is black
    fn is_black(&self, x: u32, y: u32) -> bool {
        let i = y as usize * self.stride + x as usize * self.samples;
        let channels = if self.samples >= 3 { 3 } else { 1 };
        self.pixels[i..i + channels].iter().all(|&c| c == 0)
    }
}

/// Converts a monospace font into C code.
pub fn convert_mono(font: &Font) -> String {
    let image = Image::load(&font.path);

    let cols = (image.width - font.margin) / (font.width + font.margin);
    let rows = (image.height - font.margin) / (font.height + font.margin);

    // the first grid cell is the first character of the range, and the
    // range can't go further than the glyphs drawn in the image
    let [first, last] = font.range;
    let count = (last - first + 1).min(cols * rows);

    let mut bits = Vec::new();
    for glyph in 0..count {
        let x0 = font.margin + (glyph % cols) * (font.width + font.margin);
        let y0 = font.margin + (glyph / cols) * (font.height + font.margin);
        for y in 0..font.height {
            for x in 0..font.width {
                bits.push(image.is_black(x0 + x, y0 + y));
            }
        }
    }

    // 8 pixels per byte, the last byte is completed with zeros
    let bytes: Vec<u8> = bits
        .chunks(8)
        .map(|chunk| {
            chunk
                .iter()
                .enumerate()
                .fold(0, |byte, (i, &on)| byte | ((on as u8) << (7 - i)))
        })
        .collect();

    let mut data = String::new();
    for line in bytes.chunks(10) {
        let line: Vec<String> = line.iter().map(|b| format!("0x{b:02x}")).collect();
        data += &format!("        {},\n", line.join(", "));
    }

    format!(
        "#include \"font.h\"

/* {name} - generated by cartridge conv from {path} */
const struct font {name} = {{
    .name = \"{name}\",
    .proportional = 0,
    .width = {width},
    .height = {height},
    .line_height = {line_height},
    .first = {first},
    .count = {count},
    .data = (u8 const []){{
{data}    }},
}};
",
        name = font.name,
        path = font.path.file_name().unwrap().to_string_lossy(),
        width = font.width,
        height = font.height,
        line_height = font.line_height,
    )
}
