# Credits

This project stands on the work of other people. Each entry names the licence
under which it is used. Thank you to all of them.

## Special thanks: library source code

A Wii game contains a lot of code that is not its own: Nintendo's system libraries, the C library and the Bluetooth driver.
The projects below had already worked those out for other games and released the result for everyone to use.

| Project | People | Licence | What it gives this project | Where |
|---|---|---|---|---|
| [ogws](https://github.com/doldecomp/ogws), the Wii Sports decompilation | kiwi515 and the doldecomp contributors | CC0 1.0 | NW4R graphics, layout and sound library, EGG, system library, C runtime, most of the shared headers | `libs/ogws` |
| [wii-ipl](https://github.com/koopthekoopa/wii-ipl), the Wii Menu decompilation | KoopTheKoopa and contributors | CC0 1.0 (Bluetooth part: Apache 2.0) | System library, NW4R, C library, debugger, Mii library, Bluetooth driver | `libs/ipl` |
| [Petari](https://github.com/SMGCommunity/Petari), the Super Mario Galaxy decompilation | SMGCommunity contributors | CC0 1.0 | Wii Remote library, C library, operating system parts, layout library | `libs/petari` |
| [mkw](https://github.com/doldecomp/mkw), the Mario Kart Wii decompilation | the doldecomp contributors | CC0 1.0 | NW4R file streams and mathematics | `libs/mkw` |

CC0 asks for nothing in return. The credit is given because it is deserved.

## Code inside those projects that has its own licence

These notices have to stay in the files, and they do.

| Code | Owner | Licence | Where |
|---|---|---|---|
| Bluetooth driver (bluedroid) | Broadcom Corporation, The Android Open Source Project | Apache 2.0 | `libs/ipl/libs/RVL_SDK/src/bte`, `libs/ogws/*/revolution/BTE` |
| The Wii version of that driver | muff1n1634 (muff1nOS), with changes by KoopTheKoopa | Apache 2.0, see the `NOTICE` files next to the code | the same folders |
| Mathematics functions (fdlibm) | Sun Microsystems, Inc. | free to use, copy, change and pass on while the notice is kept | the `MSL` folders |

## Tools

| Tool | People | Licence | Used for |
|---|---|---|---|
| [decomp-toolkit](https://github.com/encounter/decomp-toolkit) | Luke Street (encounter) and contributors | MIT or Apache 2.0 | taking the program apart and putting it together again |
| [dtk-template](https://github.com/encounter/dtk-template) | Luke Street (encounter) and contributors | CC0 1.0, see `tools/LICENSE.dtk-template` | the build system: `configure.py` and the scripts directly in `tools` |
| [objdiff](https://github.com/encounter/objdiff) | Luke Street (encounter) and contributors | MIT or Apache 2.0 | comparing our code with the original |
| [m2c](https://github.com/matt-kempster/m2c) | Matt Kempster and contributors | GPL 3.0 | first drafts of functions |
| [Ninja](https://ninja-build.org) | Evan Martin and contributors | Apache 2.0 | running the build |
| [pycparser](https://github.com/eliben/pycparser) | Eli Bendersky | BSD 3-Clause | reading C code |
| [GNU Binutils](https://www.gnu.org/software/binutils/) | the GNU project | GPL 3.0 | reading and writing PowerPC machine code |
| [Dolphin](https://dolphin-emu.org) | the Dolphin Emulator Project | GPL 2.0 or later | checking names while the game runs |

Apart from `dtk-template`, the tools are not included here.

## Research

- Bully@Wiiplaza published the cheat codes for the European version that confirmed several addresses (`docs/CHEAT_CODES.md`).

## Who owns the game

*Yu-Gi-Oh! 5D's Wheelie Breakers* belongs to Konami. The Wii libraries inside it belong to Nintendo, Metrowerks (Freescale) and
the companies named above. A decompilation describes their program in source form, so the licences above cover the work
of the people who wrote it down. They cannot give away rights that belong to Konami or Nintendo. This project is not
connected to or approved by either company, and the logo on the front page belongs to Konami, and no other graphics, sound, text or program of the game may be shared with it: you need your own copy (see [LEGAL.md](LEGAL.md)).
