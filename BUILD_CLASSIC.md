# Building Realmz `1.5.4` (Classic Mac 68k)

## Target Environment
- **Original Compiler / ABI**: THINK C 5.0.1 (68k, 10-slot segmented)
- **Game Sources**: `src/realmz_orig/*.c` and `src/realmz_orig/*.h` (strict C89)
- **Resources**: `resources/Realmz_resources.rsrc` (Classic Mac resource fork, non-CODE resources)

## Dependencies & Linking
- **Code Model**: Original binary was built with THINK C / Symantec C 68k segmented model (split `.c` files across segments `< 32 KB` each, enable Far Data / Separate `STRS`, link against `MacTraps` and `ANSI`).
- **Audio**: Sound Manager SFX only (no PlayerPRO music library required in this version).
- **Runtime Assets**: Merge `resources/Realmz_resources.rsrc` into the application's resource fork (in THINK C, name it `<Project>.π.rsrc`). At runtime, place the app alongside Realmz's `Data Files/` and `Scenarios/`.

## Automated Build & Verification
For an automated, one-command Classic Mac 68k build (via THINK C 5.0.1 in Systemless) and differential verification against the original `1.5.4` binary, see [iSynic/realmz-decomp](https://github.com/iSynic/realmz-decomp):

```bash
python tools/build_unified_app.py 1.5.4
```
