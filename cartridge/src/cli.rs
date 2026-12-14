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

    /// Convert a font asset into a raw C file
    // -h is used by --height, so the help is only available with --help
    #[command(disable_help_flag = true)]
    Conv {
        /// font image (PNG) to convert
        #[arg(
            value_name = "ASSET_PATH",
            required_unless_present = "config",
            conflicts_with = "config"
        )]
        asset_path: Option<PathBuf>,

        /// assets configuration file (TOML) describing the fonts
        #[arg(short, long, value_name = "PATH")]
        config: Option<PathBuf>,

        /// generated C file (with --config: folder of the generated C files)
        #[arg(short, long, value_name = "PATH")]
        output: PathBuf,

        /// width size of char in pixel
        #[arg(
            short,
            long,
            value_name = "INT",
            required_unless_present = "config",
            conflicts_with = "config"
        )]
        width: Option<u32>,

        /// height size of char in pixel
        #[arg(
            short,
            long,
            value_name = "INT",
            required_unless_present = "config",
            conflicts_with = "config"
        )]
        height: Option<u32>,

        /// margin between char in pixel
        #[arg(
            short,
            long,
            value_name = "INT",
            required_unless_present = "config",
            conflicts_with = "config"
        )]
        margin: Option<u32>,

        /// virtual alignement line height in pixel
        #[arg(
            short,
            long,
            value_name = "INT",
            required_unless_present = "config",
            conflicts_with = "config"
        )]
        line_height: Option<u32>,

        /// first and last character codes of the image
        #[arg(
            short,
            long,
            num_args = 2,
            value_names = ["FIRST", "LAST"],
            required_unless_present = "config",
            conflicts_with = "config"
        )]
        range: Option<Vec<u32>>,

        /// proportional font (each glyph cropped to its drawing)
        #[arg(short, long, conflicts_with = "config")]
        proportional: bool,

        /// Print help
        #[arg(long, action = clap::ArgAction::Help)]
        help: Option<bool>,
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
