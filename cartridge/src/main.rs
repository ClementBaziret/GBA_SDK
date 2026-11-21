mod cli;

use std::path::{Path, PathBuf};
use std::process::ExitCode;

use clap::Parser;

use cli::{Cli, Command, HeaderCommand};

fn main() -> ExitCode {
    let cli = Cli::parse();

    let result = match cli.command {
        Command::Header { command } => match command {
            HeaderCommand::Dump { gba_files } => header_dump(&gba_files),
            HeaderCommand::Gen {
                binary,
                output,
                name,
            } => {
                let name = name.unwrap_or_else(|| default_name(&binary));
                header_gen(&binary, &output, &name)
            }
        },
    };

    match result {
        Ok(()) => ExitCode::SUCCESS,
        Err(err) => {
            eprintln!("error: {err}");
            ExitCode::FAILURE
        }
    }
}

/// Internal cartridge name derived from the input file name (without extension).
fn default_name(binary: &Path) -> String {
    binary
        .file_stem()
        .map(|stem| stem.to_string_lossy().into_owned())
        .unwrap_or_default()
}

fn header_dump(gba_files: &[PathBuf]) -> Result<(), String> {
    for file in gba_files {
        println!("{}: header dump not implemented yet", file.display());
    }
    Ok(())
}

fn header_gen(binary: &Path, output: &Path, name: &str) -> Result<(), String> {
    Err(format!(
        "header generation not implemented yet (binary: {}, output: {}, name: {name})",
        binary.display(),
        output.display()
    ))
}
