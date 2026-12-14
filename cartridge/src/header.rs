//! GBA cartridge header: the first 0xC0 bytes of a ROM.
//! Reference: https://problemkaputt.de/gbatek-gba-cartridge-header.htm

pub const HEADER_SIZE: usize = 0xC0;

/// `B 0x080000C0`: jump right after the header.
/// offset = (0xC0 - 8) / 4 = 0x2E (the ARM PC is 8 bytes ahead).
const ENTRY: u32 = 0xEA00_002E;

const FIXED_VALUE: u8 = 0x96;

/// Compressed Nintendo logo checked by the BIOS at boot.
const NINTENDO_LOGO: [u8; 156] = [
    0x24, 0xFF, 0xAE, 0x51, 0x69, 0x9A, 0xA2, 0x21, 0x3D, 0x84, 0x82, 0x0A, 0x84, 0xE4, 0x09, 0xAD,
    0x11, 0x24, 0x8B, 0x98, 0xC0, 0x81, 0x7F, 0x21, 0xA3, 0x52, 0xBE, 0x19, 0x93, 0x09, 0xCE, 0x20,
    0x10, 0x46, 0x4A, 0x4A, 0xF8, 0x27, 0x31, 0xEC, 0x58, 0xC7, 0xE8, 0x33, 0x82, 0xE3, 0xCE, 0xBF,
    0x85, 0xF4, 0xDF, 0x94, 0xCE, 0x4B, 0x09, 0xC1, 0x94, 0x56, 0x8A, 0xC0, 0x13, 0x72, 0xA7, 0xFC,
    0x9F, 0x84, 0x4D, 0x73, 0xA3, 0xCA, 0x9A, 0x61, 0x58, 0x97, 0xA3, 0x27, 0xFC, 0x03, 0x98, 0x76,
    0x23, 0x1D, 0xC7, 0x61, 0x03, 0x04, 0xAE, 0x56, 0xBF, 0x38, 0x84, 0x00, 0x40, 0xA7, 0x0E, 0xFD,
    0xFF, 0x52, 0xFE, 0x03, 0x6F, 0x95, 0x30, 0xF1, 0x97, 0xFB, 0xC0, 0x85, 0x60, 0xD6, 0x80, 0x25,
    0xA9, 0x63, 0xBE, 0x03, 0x01, 0x4E, 0x38, 0xE2, 0xF9, 0xA2, 0x34, 0xFF, 0xBB, 0x3E, 0x03, 0x44,
    0x78, 0x00, 0x90, 0xCB, 0x88, 0x11, 0x3A, 0x94, 0x65, 0xC0, 0x7C, 0x63, 0x87, 0xF0, 0x3C, 0xAF,
    0xD6, 0x25, 0xE4, 0x8B, 0x38, 0x0A, 0xAC, 0x72, 0x21, 0xD4, 0xF8, 0x07,
];

/// chk = 0; for i in 0xA0..=0xBC { chk -= hdr[i] }; chk -= 0x19
fn checksum(hdr: &[u8]) -> u8 {
    hdr[0xA0..=0xBC]
        .iter()
        .fold(0u8, |chk, &b| chk.wrapping_sub(b))
        .wrapping_sub(0x19)
}

fn valid(ok: bool) -> &'static str {
    if ok { "valid" } else { "invalid" }
}

/// Prints the header the same way as the PDF example.
pub fn dump(hdr: &[u8]) {
    let entry = u32::from_le_bytes(hdr[0..4].try_into().unwrap());
    // B opcode: 24-bit signed offset in words, relative to PC + 8
    let target = ((((entry << 8) as i32) >> 6) + 8) as u32;
    println!("  entry");
    println!("    valid: {}", valid(entry & 0xFF00_0000 == 0xEA00_0000));
    println!("    raw: 0x{entry:08x}");
    println!("    opcode: b 0x{target:x}");

    // bytes 0x9C (debug) and 0x9E (cartridge key) are inside the logo
    // and are allowed to differ on a few bits
    let logo_ok = hdr[0x04..0xA0]
        .iter()
        .zip(NINTENDO_LOGO)
        .enumerate()
        .all(|(i, (&a, b))| {
            let mask = match i + 0x04 {
                0x9C => !0x84,
                0x9E => !0x03,
                _ => 0xFF,
            };
            a & mask == b & mask
        });
    let debug = hdr[0x9C] & 0x84 == 0x84;
    println!("  nintendo logo:");
    println!("    status: {}", valid(logo_ok));
    println!(
        "    debugging: {}",
        if debug { "enabled" } else { "disabled" }
    );

    println!(
        "  game title: {}",
        String::from_utf8_lossy(&hdr[0xA0..0xAC]).trim_end_matches('\0')
    );

    let code = &hdr[0xAC..0xB0];
    let date = match code[0] {
        b'A' => "2001..2003 (old)",
        b'B' => "2003.. (new)",
        b'C' => "unused (new)",
        _ => "unknown",
    };
    let language = match code[3] {
        b'J' => "Japan",
        b'E' => "USA/English",
        b'P' => "Europe/Elsewhere",
        b'D' => "German",
        b'F' => "French",
        b'I' => "Italian",
        b'S' => "Spanish",
        _ => "unknown",
    };
    println!("  game code:");
    println!("    code: {}", String::from_utf8_lossy(code));
    println!("    date: {date}");
    println!("    language: {language}");

    let maker = &hdr[0xB0..0xB2];
    println!("  marker code:");
    println!("    id: {}", String::from_utf8_lossy(maker));
    println!(
        "    developer: {}",
        if maker == b"01" {
            "Nintendo"
        } else {
            "unknown"
        }
    );

    println!(
        "  fixed value: {} ({:02x}h)",
        valid(hdr[0xB2] == FIXED_VALUE),
        hdr[0xB2]
    );
    println!("  unit code: {:02x}", hdr[0xB3]);
    println!("  device type: {:02x}h", hdr[0xB4]);
    let reserved_ok = hdr[0xB5..0xBC]
        .iter()
        .chain(&hdr[0xBE..0xC0])
        .all(|&b| b == 0);
    println!("  reserved: {}", valid(reserved_ok));
    println!("  software_ver: {:02x}h", hdr[0xBC]);

    let ours = checksum(hdr);
    println!("  checksum:");
    println!("    valid: {}", valid(hdr[0xBD] == ours));
    println!("    rom: {:02x}", hdr[0xBD]);
    println!("    our: {ours:02x}");
}

/// Builds a bootable header: entry, logo, title, fixed value and checksum.
/// Everything else stays zero.
pub fn generate(name: &str) -> [u8; HEADER_SIZE] {
    let mut hdr = [0u8; HEADER_SIZE];
    hdr[0x00..0x04].copy_from_slice(&ENTRY.to_le_bytes());
    hdr[0x04..0xA0].copy_from_slice(&NINTENDO_LOGO);

    // title: 12 uppercase chars max, zero padded
    let title = name.to_ascii_uppercase();
    let title = &title.as_bytes()[..title.len().min(12)];
    hdr[0xA0..0xA0 + title.len()].copy_from_slice(title);

    hdr[0xB2] = FIXED_VALUE;
    hdr[0xBD] = checksum(&hdr);
    hdr
}
