# Region libs: 0x80184000-0x80243400

3305 functions, nearly all library code; only `sound/sdy*` looks written for this game or its developer. "Proven" names rest on a string, a type-name string, a protocol number or a function table in the binary. "Likely" names follow behaviour, call structure and the usual order of the library. The full file list with one entry per function is in `docs/names/libs.json`.

File names and boundaries are suggestions. They follow changes of topic, constant pools, vtables and static initialisers. The binary itself gives only class names, trace strings and version strings.

## Map

| Start | Suggested files | Content |
|---|---|---|
| 80184148 | RVL_SDK/wud/WUD.c (last part) | Callbacks of the Wii Remote pairing driver |
| 8018579C | RVL_SDK/bte/ gki, hcisu_h2, uusb, bte_*, btu | OS layer of the Broadcom stack: buffers, timers, USB transport, start-up |
| 80188FD4 | RVL_SDK/bte/ bta_sys, bta_dm, bta_hh | Application layer: device manager and HID host |
| 8018EDCC | RVL_SDK/bte/ btm_* | Links, inquiry, power modes, SCO, security |
| 8019921C | RVL_SDK/bte/ btu_hcif, gap, hcicmds | HCI events in, HCI commands out (each names its opcode) |
| 8019DEA4 | RVL_SDK/bte/ hidd, hidh | HID device and host |
| 801A11D0 | RVL_SDK/bte/ l2c_* | L2CAP |
| 801A72F8 | RVL_SDK/bte/ port, rfc | RFCOMM |
| 801AD788 | RVL_SDK/bte/ sdp_* | Service discovery |
| 801B2DF0 | RVL_SDK/usb/usb.c | USB calls over IOS |
| 801B3F1C | RVL_SDK/kpad/KPAD.c | Buttons, acceleration and pointer from the remote |
| 801B6FB4 | RVL_SDK/esp/esp.c | IOS `/dev/es` calls |
| 801B76A8 | middleware/particle/bpc_*.c | Particle engine for `.bpc` effect files. `RVL_SDK/tpl/TPL.c` (801BD378) sits inside it |
| 801C38EC | RVL_SDK/homebuttonMenuLib/ | HOME menu, remote speaker, its own sound player |
| 801CF7E0 | RVL_SDK/homebuttonMenuLib/nw4hbm/ | Private copy of NW4R lyt, math and ut used only by the HOME menu |
| 801DF8BC | RVL_SDK/mix, syn, seq | Mixer, wavetable synthesizer, MIDI sequencer (used by the HOME menu) |
| 801E3124 | sound/sdy*.c | The game's sound driver on top of nw4r snd |
| 801F09D8 | RevoEX/wd, mp, ncd | Local wireless with Nintendo DS (wd, mp) and network configuration (ncd) |
| 801F5AA0 | nw4r/snd | Sound library, object files in alphabetical order |
| 80216030 | nw4r/ut | Lists, tags, DVD streams, locked cache, fonts, text writer |
| 8021B7D8 | nw4r/db | Panic and warning output |
| 8021BD3C | nw4r/g3d/res | Access to BRRES model, texture and animation data |
| 80224890 | nw4r/g3d | Animation objects, GX state cache, world/view/draw, scene objects |
| 80241EE0 | nw4r/math | Tables for exp, log, sine, arctangent; matrices; frustum |

## sdy sound driver

The game calls a `Sdy_*` function, which fills a free slot of a 32-entry command ring (0x144 bytes each). `Sdy_MainThread` accepts commands into 256 request slots (0x50 bytes each, 803697C8), then starts and steers them with nw4r `SoundHandle`s. Several id-number ranges select the kind of sound (0x3A7-0x500 is treated as positional). The game overrides `Sound3DEngine` (vtable 802A1E88) to change volume, pan and ambience.

## Particle engine

Types select functions through small tables: create 803B5E20, destroy 803B5E38, update 803B5E40. A definition (0x7E0) holds curves of 0x80 bytes each; the running instance (0x700) mirrors them with curves of 0x60. An emitter (0x40) creates instances. A particle is a quad with four 0x24-byte vertices. The name prefix `Bpc` comes from the file extension; the real product name is unknown.

## nw4r snd classes

`BasicSound` is the parent of `SeqSound`, `StrmSound`, `WaveSound`; `BasicPlayer` of `SeqPlayer`, `StrmPlayer`, `WsdPlayer`. `SoundArchivePlayer` starts sounds from a `DvdSoundArchive`. `Channel` plays a note through `Voice`, which drives up to four `AxVoice` per channel. `SoundThread` runs the update, `TaskManager` and `TaskThread` load data.

## nw4r g3d classes

Every class returns its own type-name string, so these names are proven.

- `G3dObj`: `ScnObj` (`ScnLeaf`: `ScnMdlSimple`, `ScnMdl`), (`ScnGroup`: `ScnRoot`, `ScnLOD`); `AnmObj`.
- `AnmObj` kinds: `Vis`, `MatClr`, `TexPat`, `TexSrt`, `Chr`, `Shp`. Each has a base and a `Res` class. The three material kinds add `Node` and `Override`, `Chr` adds `Node` and `Blend`.
- `ScnRoot` runs a frame through `G3dProc` tasks: 1 world matrices, 2 materials, 4 view matrices, 5 gather for drawing. Then `ZSort`, `DrawOpa`, `DrawXlu`.
- `ScnMdlSimple` keeps animation objects at +0x124 (Chr, Vis, MatClr, TexPat, TexSrt); `ScnMdl` adds Shp at +0x138 and copies material data before changing it.
- Models carry byte code named `NodeTree`, `NodeMix`, `DrawOpa`, `DrawXlu`.

## Open questions

- 26 functions stay unnamed: 25 of at most 28 bytes (mostly empty stubs and setters) and the small destructor 801D16FC.
- 807 names carry only the general evidence "position in the library object order, behaviour and call structure" (802 likely, 5 guess). Recheck these first when a name matters.
- Guesses to check first: the texture environment callbacks 8022C9DC-8022D338, billboard functions 802310E0-80232008, `IndMtxOp` (class name not in the binary), and matrix helpers 802245A0-8022478C.
- 8021DB48 and 8021FE80 are second versions of the `Bind` functions, called by the game. Their real names are unknown.
- Sort helpers (80234AF8, 802350B4, 80235670, 8023B0F8, 8023B478, 8023B7F8) are library templates; the names only describe them.
- The mp files and ncdsystem.c interleave near 801F5574-801F59A0, so that boundary is wrong somewhere.
- Struct sizes in `libs.h` are certain only where the comment says so. Tracks in `NwStrmPlayer` and fields of `NwVoice` 0x98-0xB4 need more reading.
- The exact release of the libraries is not known. The system library fits the version that petari calls `RMGK01`; NW4R sound is older than the one in ogws.
