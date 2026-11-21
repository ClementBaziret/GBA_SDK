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
    Header {
        #[command(subcommand)]
        command: HeaderCommand,
    },
}

#[derive(Debug, Subcommand)]
pub enum HeaderCommand {
    /// dump / display cartridge header information
    Dump {
        /// GBA ROM files to inspect
        #[arg(value_name = "GBA_FILES")]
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

        /// internal cartridge name (default: filename)
        #[arg(short, long)]
        name: Option<String>,
    },
}
