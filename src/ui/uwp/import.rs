// Game Vault fork: the first start of a game takes its progress from RetroArch's Mupen64Plus-Next.
// That core keeps everything in one .srm: EEPROM, four Controller Paks, SRAM, FlashRAM. SRAM and FlashRAM are
// stored there as little-endian words, here in cartridge (big-endian) order.

use crate::ui;

const EEPROM: usize = 0x800;
const PAKS: usize = 0x8000 * 4;
const SRAM: usize = 0x8000;
const FLASH: usize = 0x20000;

#[derive(Default, Debug, PartialEq)]
struct Parts {
    eeprom: Option<Vec<u8>>,
    paks: Option<Vec<u8>>,
    sram: Option<Vec<u8>>,
    flash: Option<Vec<u8>>,
}

fn used(data: &[u8]) -> bool {
    data.iter().any(|byte| *byte != 0xFF) && data.iter().any(|byte| *byte != 0)
}

fn swap_words(data: &[u8]) -> Vec<u8> {
    data.chunks_exact(4)
        .flat_map(|word| [word[3], word[2], word[1], word[0]])
        .collect()
}

fn split(srm: &[u8]) -> Option<Parts> {
    if srm.len() != EEPROM + PAKS + SRAM + FLASH {
        return None;
    }
    let (eeprom, rest) = srm.split_at(EEPROM);
    let (paks, rest) = rest.split_at(PAKS);
    let (sram, flash) = rest.split_at(SRAM);
    Some(Parts {
        eeprom: used(eeprom).then(|| eeprom.to_vec()),
        paks: used(paks).then(|| paks.to_vec()),
        sram: used(sram).then(|| swap_words(sram)),
        flash: used(flash).then(|| swap_words(flash)),
    })
}

/// Runs right after ui::storage::init. Saves and states are named after the game file, like RetroArch's, so
/// Game Vault can show, back up and restore them.
pub(crate) fn name_after_game(ui: &mut ui::Ui) {
    let Some(stem) = std::env::var("G64_SAVE_STEM").ok().filter(|s| !s.is_empty()) else {
        return;
    };
    let paths = &mut ui.storage.paths;
    for path in [
        &mut paths.eep_file_path,
        &mut paths.sra_file_path,
        &mut paths.fla_file_path,
        &mut paths.pak_file_path,
        &mut paths.sdcard_file_path,
        &mut paths.romsave_file_path,
        &mut paths.savestate_file_path,
    ] {
        if let Some(extension) = path.extension().and_then(|e| e.to_str()) {
            let name = format!("{stem}.{extension}");
            path.set_file_name(name);
        }
    }
}

/// Runs between name_after_game and load_saves. Never touches a game that already has a save.
pub(crate) fn from_retroarch(ui: &ui::Ui) {
    let Some(source) = std::env::var_os("G64_IMPORT_SRM") else {
        return;
    };
    let paths = &ui.storage.paths;
    let targets = [
        &paths.eep_file_path,
        &paths.pak_file_path,
        &paths.sra_file_path,
        &paths.fla_file_path,
    ];
    if targets.iter().any(|path| path.exists()) {
        return;
    }
    let Some(parts) = std::fs::read(source).ok().and_then(|srm| split(&srm)) else {
        return super::entry::log("import: the RetroArch save has an unknown layout; left alone");
    };
    let types = &ui.storage.save_type;
    let flash_game = types.contains(&ui::storage::SaveTypes::Flash);
    for (path, data, wanted) in [
        (targets[0], parts.eeprom, true),
        (targets[1], parts.paks, true),
        (targets[2], parts.sram, !flash_game),
        (targets[3], parts.flash, flash_game),
    ] {
        let Some(data) = data.filter(|_| wanted) else {
            continue;
        };
        match std::fs::write(path, data) {
            Ok(()) => super::entry::log(&format!("import: RetroArch progress -> {}", path.display())),
            Err(error) => super::entry::log(&format!("import: {}: {error}", path.display())),
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn splits_a_retroarch_save() {
        let mut srm = vec![0xFF; EEPROM + PAKS + SRAM + FLASH];
        assert_eq!(split(&srm), Some(Parts::default()));
        srm[3] = 7;
        srm[EEPROM + PAKS..EEPROM + PAKS + 4].copy_from_slice(&[4, 3, 2, 1]);
        let parts = split(&srm).unwrap();
        assert_eq!(parts.eeprom.unwrap()[3], 7);
        assert_eq!(parts.sram.unwrap()[..4], [1, 2, 3, 4]);
        assert!(parts.paks.is_none() && parts.flash.is_none());
        assert_eq!(split(&srm[1..]), None);
    }
}
