mod cli;
mod font;
mod header;

use std::path::Path;

use clap::Parser;

use cli::{Cli, Command, HeaderCommand};

fn main() {
    let cli = Cli::parse();

    match cli.command {
        Command::Header { command } => match command {
            HeaderCommand::Dump { gba_files } => {
                for file in gba_files {
                    header_dump(&file);
                }
            }
            HeaderCommand::Gen {
                binary,
                output,
                name,
            } => {
                // default name: output filename without extension
                let name = name
                    .unwrap_or_else(|| output.file_stem().unwrap().to_string_lossy().into_owned());
                header_gen(&binary, &output, &name);
            }
        },
        Command::Build { clean } => build(clean),
        Command::Emu {
            rom,
            start,
            fullscreen,
        } => emu(&rom, start, fullscreen),
        Command::Conv {
            asset_path,
            config,
            output,
            width,
            height,
            margin,
            line_height,
            range,
            proportional,
            help: _,
        } => {
            let config_mode = config.is_some();
            let fonts = match config {
                Some(config) => font::read_config(&config),
                None => {
                    let path = asset_path.unwrap();
                    vec![font::Font {
                        name: path.file_stem().unwrap().to_string_lossy().into_owned(),
                        path,
                        width: width.unwrap(),
                        height: height.unwrap(),
                        margin: margin.unwrap(),
                        line_height: line_height.unwrap(),
                        proportional,
                        range: {
                            let range = range.unwrap();
                            [range[0], range[1]]
                        },
                    }]
                }
            };
            for font in &fonts {
                font::print(font);
                if font.proportional {
                    println!("  -> proportional fonts are not supported yet, skipped");
                    continue;
                }
                let file = match config_mode {
                    true => output.join(format!("{}.c", font.name)),
                    false => output.clone(),
                };
                std::fs::write(&file, font::convert_mono(font)).expect("cannot write the C file");
                println!("  -> {}", file.display());
            }
        }
    }
}

fn header_dump(file: &Path) {
    let rom = std::fs::read(file).expect("cannot read the ROM");
    if rom.len() < header::HEADER_SIZE {
        eprintln!("{}: too small to have a header", file.display());
        return;
    }
    println!("{}:", file.display());
    header::dump(&rom[..header::HEADER_SIZE]);
}

fn header_gen(binary: &Path, output: &Path, name: &str) {
    let code = std::fs::read(binary).expect("cannot read the binary");
    let mut rom = header::generate(name).to_vec();
    rom.extend_from_slice(&code);
    std::fs::write(output, rom).expect("cannot write the ROM");
}

/// Runs the Makefile of the GBA project (gba/), or its `clean` rule.
fn build(clean: bool) {
    let mut make = std::process::Command::new("make");
    make.args(["-C", "gba"]);
    if clean {
        make.arg("clean");
    }
    let status = make.status().expect("cannot run make");
    if !status.success() {
        std::process::exit(1);
    }
}

/// Starts the ayyboy-advance emulator (`ayydbg` must be in the PATH).
fn emu(rom: &Path, start: bool, fullscreen: bool) {
    let mut ayydbg = std::process::Command::new("ayydbg");
    ayydbg.arg("--rom").arg(rom);
    if start {
        ayydbg.arg("--start");
    }
    if fullscreen {
        ayydbg.arg("--fullscreen");
    }
    ayydbg
        .status()
        .expect("cannot run ayydbg (is it in your PATH?)");
}
