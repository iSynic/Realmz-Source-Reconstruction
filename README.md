# Realmz Source Reconstruction (`5.1.5`)

Clean, chronological C89 source-code reconstruction of **Realmz** (1994–2002) under `src/realmz_orig/`, organized to align directly with [Realmz-Castle/realmz](https://github.com/Realmz-Castle/realmz).

- **Snapshot**: `5.1.5` (16 / 22)
- **Original Compiler**: THINK C 6 / Symantec C 7 (68k, 15-slot segmented, separate STRS 0)
- **Audio Dependency**: `libs/playerpro4/`
- **Build Notes**: See [`BUILD_CLASSIC.md`](BUILD_CLASSIC.md)
- **Decompilation & automated verification suite**: [iSynic/realmz-decomp](https://github.com/iSynic/realmz-decomp)

## Version History

| Tag | Year | Summary |
|---|---:|---|
| `v1.2.2` | 1994 | Initial Classic Mac 68k C89 baseline (THINK C 5.0.1, Sound Manager SFX). |
| `v1.5.4` | 1994 | Compressed resource support and early gameplay/UI fixes. |
| `v1.6.2` | 1995 | Desktop backdrop preference handling and scenario polish. |
| `v2.0.4` | 1995 | Expanded 2.x engine mechanics, preferences, and scenario support. |
| `v2.2` | 1995 | Added background MOD/MAD music support via early PlayerPRO 4 (pre-'BGGB'). |
| `v2.2.2` | 1995 | 2.2.x maintenance updates and music segment adjustments. |
| `v2.4` | 1995 | Support for Destroy the Necronomicon and Data S spell loading. |
| `v2.5` | 1996 | Major engine transition (expanded map/scenario structures and THINK C 6 layout). |
| `v3.0` | 1996 | 3.x map architecture (0x7110 stride), expanded menus, and full PlayerPRO 4 ('BGGB') audio. |
| `v3.1` | 1996 | 3.1 engine refinements across combat, spells, and scenario handling. |
| `v3.3` | 1996 | Alternate Realmz Interface (PixPat), Bag of Holding, Data I2, and PC Editor 3.2 support. |
| `v4.1.2` | 1997 | Character conversion utilities, 68020+ build target, and 4.x scenario expansions. |
| `v4.2` | 1997 | Combat Haste/possession fixes and Divinity Bag of Holding path support. |
| `v4.3.4` | 1997 | 64-byte preferences (Finder tags), Desert tileset, Portraits/Tacticals folders, and Data Solids. |
| `v5.1` | 1998 | Custom race/caste loading (Data Race / Data Caste) and 5.x gameplay updates. |
| `v5.1.5` | 1998 | Snow tileset, per-scenario Data Spell/Race/Caste overrides, and final THINK C release. |

## License

Non-commercial historical preservation under **CC BY-NC-SA 4.0** (see `LICENSE`). Original Realmz game and design © Tim Phillips / Fantasoft.
