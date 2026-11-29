use std::path::PathBuf;

use clap::{Parser, Subcommand};

/// Cartridge SDK CLI entry
#[derive(Debug, Parser)]
#[command(name = "cartridge", bin_name = "cartridge", version)]
pub struct Cli {
    #[command(subcommand)]
    pub command: Command,
}

#[derive(Debug, Subcommand)]
pub enum Command {
    /// Cartridge header interface
    #[command(name = "hdr")]
    Header {
        #[command(subcommand)]
        command: HeaderCommand,
    },

    /// build abstraction
    Build {
        /// remove the build files instead of building
        #[arg(short, long)]
        clean: bool,
    },

    /// start the GBA emulator
    Emu {
        /// rom to emulate
        #[arg(short, long, value_name = "PATH")]
        rom: PathBuf,

        /// automatically start the emulator
        #[arg(short, long)]
        start: bool,

        /// start the emulator in fullscreen mode
        #[arg(short, long)]
        fullscreen: bool,
    },
}

#[derive(Debug, Subcommand)]
pub enum HeaderCommand {
    /// dump / display cartridge header information
    Dump {
        /// GBA ROM files to inspect
        #[arg(value_name = "GBA_FILES", required = true)]
        gba_files: Vec<PathBuf>,
    },

    /// header generation
    Gen {
        /// input binary file
        #[arg(short, long, value_name = "FILE")]
        binary: PathBuf,

        /// output filename
        #[arg(short, long, value_name = "FILE")]
        output: PathBuf,

        /// internal cartridge name (default: output filename)
        #[arg(short, long)]
        name: Option<String>,
    },
}
