# Building Realmz `7.0.9` (Classic Mac 68k)

## Target Environment
- **Original Compiler / ABI**: Metrowerks CodeWarrior 68k Far-Model (CODE 1, Divine Right DVRT)
- **Game Sources**: `src/realmz_orig/*.c` and `src/realmz_orig/*.h` (strict C89)
- **Resources**: `resources/Realmz_resources.rsrc` (Classic Mac resource fork, non-CODE resources)

## Dependencies & Linking
- **Code Model**: Original binary was built with Metrowerks CodeWarrior 68k Far-Model (32-bit code & far data; link against MacOS Toolbox + MSL/ANSI 68k Far libraries).
- **PlayerPRO Audio (`libs/playerpro5/`)**: Compile and link all C89 sources under `libs/playerpro5/src/` with `libs/playerpro5/include/` on the include path (provides `RInitMusic`, `RLoadMusic`, `RPlayMusic`, etc.).
- **Runtime Assets**: Merge `resources/Realmz_resources.rsrc` into the application's resource fork. At runtime, place the app alongside Realmz's `Data Files/` (including `Data Files/The Family Jewels`) and `Scenarios/`.

## Automated Build & Verification
For an automated, one-command Classic Mac 68k build (via THINK C 5.0.1 in Systemless) and differential verification against the original `7.0.9` binary, see [iSynic/realmz-decomp](https://github.com/iSynic/realmz-decomp):

```bash
python tools/build_unified_app.py 7.0.9
```
