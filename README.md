# Realmz Source Reconstruction (`8.0.7`)

Clean, chronological C89 source-code reconstruction of **Realmz** (1994–2002) under `src/realmz_orig/`, organized to align directly with [Realmz-Castle/realmz](https://github.com/Realmz-Castle/realmz).

- **Snapshot**: `8.0.7` (22 / 22)
- **Original Compiler**: Metrowerks CodeWarrior 68k Far-Model (CODE 1 + CODE 2 ANSI, 800x600)
- **Audio Dependency**: None (Sound Manager SFX only)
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
| `v6.1.2` | 1999 | CodeWarrior 68k Far-Model port, The Family Jewels resource split, and PlayerPRO 5 (MADH). |
| `v6.2` | 1999 | 20-deep AP subroutine call stack, new AP opcodes (76-78, 105, 111-112), and new spell animations. |
| `v7.0.4` | 2000 | Myriad Myr* portability wrappers, stat cap raised to 30, and extended attacks/round. |
| `v7.0.9` | 2000 | Divine Right 7.0.9 scenario-testing and developer engine extensions. |
| `v7.1.2` | 2000 | Realmz Update Gems 1-7 support, 6000-entry journal, and final 640x480 release. |
| `v8.0.7` | 2002 | Final Fantasoft Classic Mac 68k release (800x600 widescreen UI, 15x13 viewport, QuickInfo bar, 16-byte death queue, PlayerPRO removed). |

## License

Non-commercial historical preservation under **CC BY-NC-SA 4.0** (see `LICENSE`). Original Realmz game and design © Tim Phillips / Fantasoft.
