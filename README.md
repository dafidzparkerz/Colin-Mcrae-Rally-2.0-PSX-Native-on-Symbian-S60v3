# Colin McRae Rally 2.0: static recompilation for Symbian S60v3

Colin McRae Rally 2.0 (PlayStation, USA) running **natively on Symbian S60 3rd Edition phones** such as the Nokia E72. This is not an emulator, and there is no decompilation of this game either: a tool translates the game's MIPS program into C on your computer, the C is compiled for the phone's ARM11 processor, and the PlayStation's graphics, geometry, sound, film, disc and memory card parts are replaced by code written for the phone.

**No game data is included**, no translated game code and no ready-made .sisx. You need your own disc: USA version, SLUS-01222, as 2 `.bin` tracks of 2352 byte sectors.

## Features
- Software renderer in whole-number and ARM assembler code: no graphics chip or float unit needed
- Films, music, co-driver and sound effects
- The whole disc in one packed `.cdz` file: 205 MB instead of 488 MB
- Save states, and the game's own memory card
- 3D resolution AUTO, 320x240, 256x192 or 192x144: only the 3D picture gets smaller, text and speedometer stay sharp
- Detail LIGHT for more speed (shorter view, no reflections on the cars, simpler light and clouds) or FULL as on the PlayStation; cars, physics and times are the same in both
- The race keeps its right speed even when the phone draws late
- Vibration, and a launcher with key settings

## State
Version 1.0. On the Nokia E72 version 0.3 ran at 22-28 fps with the 3D resolution on AUTO. Later versions are lighter, above all with many cars in view and at 320x240, but version 1.0 with Detail LIGHT was measured only in an emulator on a PC, not yet on a phone.

Not tested: the end of a rally stage, split screen, and the Nokia E6 build.

## Install
1. Pack your disc (needs gcc and Python 3): `python3 tools/cdz/pack.py "Track 1.bin" "Track 2.bin" CMR2.cdz`
2. Make the folder `Data\rally` on the memory card (`E:\Data\rally`) and copy `CMR2.cdz` into it. The original track 1 `.bin` works too, but is twice as large
3. Install the .sisx, open "Colin McRae 2.0" and choose PLAY GAME

A save state only fits the program version that made it. The game's own saves lie in `Data\rally\card` and stay valid. If something goes wrong, `log.txt` and `crash.txt` in `Data\rally` tell where.

Instructions in Indonesian: [PETUNJUK.md](PETUNJUK.md).

## Keys (can be changed in the launcher)
| Key | PlayStation | In the race |
|---|---|---|
| Left / right | D-pad | steer |
| OK, S or 5 | X | accelerate, choose in menus |
| A | Square | brake, reverse |
| D | Circle | |
| E | Triangle | back in menus |
| W / R / Q / T | L1 / R1 / L2 / R2 | |
| Left soft key | Start | pause, skip a film |
| Space | | save / load state |
| Call | | FPS display |

What the buttons do in the race can be seen and changed in the game's own controller menu.

## Build
1. `python3 tools/prepare.py rally <.cue or folder of your disc>` takes the program from your disc
2. `bash tools/mk.sh rally` translates it into `build/rally/gen` and builds the PC test program
3. `bash tools/arm.sh rally` builds the phone's code, `build/rally/all.o`
4. `FILM=1 tools/run.sh film`, `tools/run.sh logo` and then `python3 tools/art.py` make the icon and launcher pictures in `symbian/data`. They are the game's art: do not publish them
5. Put `SIGNKEY=<path of your .cer/.key without extension>` in `local.env`
6. `./build_symbian.sh` makes `dist/ColinMcRaeRally2_S60v3.sisx`; `./build_symbian.sh e6` a build for the Nokia E6 (untested)

Tools: Linux, GnuPoc with GCCE and the S60 3.2 SDK (`~/symbian/env.sh` sets the paths), clang of the Android NDK 28 in `~/Android/Sdk/ndk`, Python 3 with Pillow, and the Unicorn library for the emulator (its path is in `tools/arn.sh`).

## How it fits together
| Path | Contents |
|---|---|
| `games/rally/` | what belongs to this game alone: settings, replaced functions, fast geometry routines, order of the code, test scripts |
| `tools/rec.py` | the translator: MIPS program and its 5 overlays to C |
| `tools/cdz/` | packs the disc and checks the result |
| `engine/src/rt.c` | the console around the program: clock, pads, memory card, frame skip |
| `engine/src/gpu.c`, `gte.c`, `spu.c`, `film.c` | graphics, geometry unit, sound, films |
| `engine/src/disc.c`, `cdz.c`, `engine/any/cdx.c` | the disc: `.bin` or packed `.cdz` |
| `engine/src/state.c`, `popup.c` | save states and their window |
| `symbian/src/main.cpp` | launcher, screen, sound output, keys, log |
| `engine/pc/` | test program for Linux and the ARM11 emulator |

`tools/run.sh NAME` plays a key script from `games/rally/test` on the PC and collects pictures; `tools/arn.sh rally SCRIPT` runs the phone's code in the emulator.

## License
GPL-3.0, see `LICENSE`; other people's parts are listed in `THIRD_PARTY_NOTICES.md`. Colin McRae Rally 2.0 belongs to its owners; this is an unofficial project without any game files.
