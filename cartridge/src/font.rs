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
