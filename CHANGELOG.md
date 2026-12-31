# Changelog

## v2.1

- **Nintendo DS FileSystemPacked archives** (`FileSystem.pak`, *American Girl: Julie Finds a Way*): the magic-less member table is recognised (it is no longer mistaken for a Game Freak GF1MOT file), and `wszst extract` unpacks every member, decoding the LZ-compressed 8 KB banks natively. Members are written as `<index>_<CRC-32 of path>.bin`.

- **Error reporting on the web version**: script errors and failed tool workers are reported to Sentry so a problem on your device can be fixed. It is skipped by browsers too old for it and when Do Not Track or Global Privacy Control is on, and sends no personal data and none of your files (`web/site/sentry.js`).
- **Legacy Mac build** (`nintoolbox-macos-legacy-ppc.tar.gz`): the command-line tools for PowerPC Macs on Mac OS X 10.3 and later (G3 and up), cross-built with GCC 14 and checked to use only what 10.3.9 has. Sentry, ctrtool and vgmtrans are left out.

- **Viewers on the web version**: GLB results open in a 3D viewer (orbit, wireframe, every animation clip), and the songs of an unpacked BRSAR, BFSAR, BCSAR or SDAT play in the browser with their own SoundFont, each MIDI channel on its own row to mute, solo, pause and loop, laid out like GodModeWii.
- **View & Edit on the web version**: open any game file in one step (textures as images, models and KCL collision in 3D, streams, archives as a browsable list), edit BMG, KMP, PAT, layouts and RBNK as text and rebuild the game file, and look at anything else in a hex viewer. Every result can be opened the same way, including audio, video and OBJ.
- **Courses & Banks tab** (web and desktop): KCL ↔ OBJ, KMP ↔ text, PAT ↔ text, RBNK ↔ XML, BFSAR/BCSAR → XML or files.

## v2.0

The biggest nintoolbox release yet: **2,332 commits** since v1.2, and native support for **1,087 formats**, up from 230. Every count below is a row in the README's format tables.

| Category | v1.2 | v2.0 |
| --- | ---: | ---: |
| Archives & containers | 84 | **325** |
| 3D models & geometry | 42 | **137** |
| Textures & 2D graphics | 53 | **167** |
| Audio, sound & music | 9 | **215** |
| Layouts, text & game data | 14 | **185** |
| Compression & encoding | 28 | **58** |
| **Total (native)** | **230** | **1,087** |
| Passthrough (external tools) | 13 | 16 |

### Highlights

- **Web version** at [nintoolbox.quatricsoftware.com](https://nintoolbox.quatricsoftware.com): every tool compiled to WebAssembly from the latest source. Unpack whole games recursively, convert, and pack them back in the browser; files never leave the computer. The passthrough tools come along: wit (Wii/GameCube discs), ndstool (DS), ctrtool and makerom (3DS), hactool and hacBrewPack (Switch), wud2app (Wii U), vgmtrans, 7-Zip and mobipeg.
- **GUI**: new Textures, Models, Audio, Text & Layout, Disc Images and Command Line tabs next to Unpack and Pack, and several commands queued in one run.
- **Sound archives to MIDI + SoundFont, natively**: BRSAR (Wii), BFSAR/BCSAR (Wii U, Switch, 3DS), SDAT (DS) and standalone RBNK/RWAR banks become one `.mid` per sequence and one `.sf2` per bank. Real sequence players for RSEQ/CSEQ/FSEQ and DS SSEQ (loops, calls, variables, conditionals), plus GBA MP2k (Sappy) ROMs, JAudio1 `.jam`, Procyon DSE `.sed` and more.
- **Built-in MIDI to WAV renderer**: sequences are rendered through their own SoundFonts without clipping, with optional reverb (`--midi-reverb`), declicking (`--midi-declick`) and channel muting (`--midi-mute`); full-disk errors leave no truncated files.
- **Hundreds of new 3D model formats to GLB**, checked with cgltf and the Khronos validator: J3D BMD/BDL, Pikmin `.mod`, Granny 2 `.gr2`, Alchemy IGZ, Ninja NJCM, PowerVR POD (Miitomo), Mii bodies, Metroid Prime Hunters, Manhunt 2, Kirby Air Riders, Speed 2, Krome, Kylotonn, Petz, Barnyard and many more, with skeletons, skinning and animation clips where the game has them; STL, PLY, MD2 and MD3 as well.
- **Archives from across the libraries of six consoles**: Harmonix Ark (Guitar Hero, Rock Band), Neversoft `.pak.ngc`, Blue Castle `.big`, Atlus NDX, Treasure MRG, Capcom Ghost Trick MODS/GML1, Humongous `.rez`, Sakura Wars, Konami ZMB and hundreds more, all extracted recursively by `wszst xx` with textures, models and audio decoded on the way.
- **Game data**: BYML v1 to 7 (with YAML output), BFRES sub-model and animation import, little-endian BMG round trips, plus format censuses of the DS and Wii libraries (`docs/ds-census`, `docs/wii-census`) that drove this release's coverage.
- **Nightly builds** with the full changelog in their release notes, published even when a single target fails.

The full list of formats, with games and decode/encode status, is in [README.md](README.md) and [docs/FORMATS.md](docs/FORMATS.md).

## v1.2

See the [v1.2 release](https://github.com/quatric/nintoolbox/releases/tag/v1.2).
