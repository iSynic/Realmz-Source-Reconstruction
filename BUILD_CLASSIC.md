# Building Realmz `4.3.4` (Classic Mac 68k)

## Target Environment
- **Original Compiler / ABI**: THINK C 6 / Symantec C 7 (68k, 15-slot segmented, separate STRS 0)
- **Game Sources**: `src/realmz_orig/*.c` and `src/realmz_orig/*.h` (strict C89)
- **Resources**: `resources/Realmz_resources.rsrc` (Classic Mac resource fork, non-CODE resources)

## Dependencies & Linking
- **Code Model**: Original binary was built with THINK C / Symantec C 68k segmented model (split `.c` files across segments `< 32 KB` each, enable Far Data / Separate `STRS`, link against `MacTraps` and `ANSI`).
- **PlayerPRO Audio (`libs/playerpro4/`)**: Compile and link all C89 sources under `libs/playerpro4/src/` with `libs/playerpro4/include/` on the include path (provides `RInitMusic`, `RLoadMusic`, `RPlayMusic`, etc.).
- **Runtime Assets**: Merge `resources/Realmz_resources.rsrc` into the application's resource fork (in THINK C, name it `<Project>.π.rsrc`). At runtime, place the app alongside Realmz's `Data Files/` and `Scenarios/`.

## Automated Build & Verification
For an automated, one-command Classic Mac 68k build (via THINK C 5.0.1 in Systemless) and differential verification against the original `4.3.4` binary, see [iSynic/realmz-decomp](https://github.com/iSynic/realmz-decomp):

```bash
python tools/build_unified_app.py 4.3.4
```
