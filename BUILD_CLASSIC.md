# Building Realmz `8.0.7` (Classic Mac 68k)

## Target Environment
- **Original Compiler / ABI**: Metrowerks CodeWarrior 68k Far-Model (CODE 1 + CODE 2 ANSI, 800x600)
- **Game Sources**: `src/realmz_orig/*.c` and `src/realmz_orig/*.h` (strict C89)
- **Resources**: `resources/Realmz_resources.rsrc` (Classic Mac resource fork, non-CODE resources)

## Dependencies & Linking
- **Code Model**: Original binary was built with Metrowerks CodeWarrior 68k Far-Model (32-bit code & far data; link against MacOS Toolbox + MSL/ANSI 68k Far libraries).
- **Audio**: Sound Manager SFX only (no PlayerPRO music library required in this version).
- **Runtime Assets**: Merge `resources/Realmz_resources.rsrc` into the application's resource fork. At runtime, place the app alongside Realmz's `Data Files/` (including `Data Files/The Family Jewels`) and `Scenarios/`.

## Automated Build & Verification
For an automated, one-command Classic Mac 68k build (via THINK C 5.0.1 in Systemless) and differential verification against the original `8.0.7` binary, see [iSynic/realmz-decomp](https://github.com/iSynic/realmz-decomp):

```bash
python tools/build_unified_app.py 8.0.7
```
