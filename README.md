<p align="center">
  <img src="docs/images/logo.png" alt="Logo of Yu-Gi-Oh! 5D's Wheelie Breakers" width="520">
</p>

# Yu-Gi-Oh! 5D's Wheelie Breakers - decompilation

A **matching decompilation** of *Yu-Gi-Oh! 5D's Wheelie Breakers* for the Wii (USA version, game ID **RYOEA4**).
It is source code in C and C++ that compiles back into the original program, function by function, with notes that explain what each function does.

You can use it to learn how the game works: races, bike physics, card effects, computer opponents, story, menus and sound.

> [!IMPORTANT]
> **You need your own copy of the game.** Apart from the logo above, this repository holds no graphics, sound or program files of the game. It is an unofficial fan project, not affiliated with or
> endorsed by Konami or Nintendo. Read the [legal and copyright notice](LEGAL.md).

**Contents:** [Status](#status) · [Example](#what-the-code-looks-like) · [How it works](#how-it-works) · [Build](#build) · [Folders](#folders) · [Documentation](#documentation) · [Contributing](#contributing) · [Credits](#credits) · [Legal](#legal)

## Status

| State on 23 December 2026 | Functions that match | Share of the code bytes |
|---|---|---|
| Everything | 8,111 of 8,135 (99.7 %) | 98.6 % |
| The game's own code | 3,285 of 3,295 (99.7 %) | 98.7 % |
| Nintendo and compiler libraries | 4,826 of 4,837 (99.8 %) | 99.2 % |

**Matching** means every instruction is the same, and every call, variable and constant points to the right place.

10 functions of the game and 11 library functions are left. The build takes the machine code of those from your copy of the game, so the
result is always complete and identical to the original (SHA-1 `e8e4b53e72e5e11692be79bf92e424f216f4f19f`). The end of
[docs/PATTERNS.md](docs/PATTERNS.md) lists them. The other 3 entries are tables and padding.

## What the code looks like

The machine code of a function starts like this:

```asm
94 21 FF F0    stwu  r1, -0x10(r1)
7C 08 02 A6    mflr  r0
38 A0 00 01    li    r5, 0x1
90 01 00 14    stw   r0, 0x14(r1)
```

The same function as source:

```c
/* Takes life from the monster without looking at its defence. A negative value heals it. Returns 0 when the
 * life has run out, otherwise 1. */
s32 RaceMonster_ReduceLife(RaceMonster *self, s32 damage) {
    s32 alive = 1;

    if ((self->life -= damage) <= 0) {
        self->life = 0;
        if (fn_80038B28(self->duel)) {
            /* Ask for the destruction (state 5); in state 2 the request has to wait in nextState. */
            if (self->state == 2) {
                self->nextState = 5;
            } else if (self->state < 5) {
                self->state = 5;
            }
        }
        alive = 0;
    }
    /* After healing, the maximum follows the life. */
    if (self->life > self->maxLife) {
        self->maxLife = self->life;
    }
    return alive;
}
```

It takes life points from a monster during a race. File: [src_hand/8006E2DC.c](src_hand/8006E2DC.c).

## How it works

1. **Your own game:** the program file `main.dol` comes from a copy you own. It is never part of this repository.
2. **Take it apart:** decomp-toolkit splits the program into 8,135 functions.
3. **Write source:** each function is worked out and written as readable C or C++.
4. **Compile:** the same kind of compiler the game was made with builds it.
5. **Compare:** every instruction must be the same. If it is not, change the source and go back to step 4.

## Build

You need:
- [Python 3](https://www.python.org) and [Ninja](https://ninja-build.org)
- `main.dol` from your own copy of the USA version. Put it at `orig/RYOEA4/sys/main.dol`
- the Metrowerks CodeWarrior compilers for GameCube and Wii. They are commercial software, so they are not included and not downloaded. The
  main version is GC/3.0a5.2; `configure.py` and `config/RYOEA4` name the others

Then:

```
python configure.py --compilers PATH_TO_COMPILERS
ninja
```

On Windows, `build.bat PATH_TO_COMPILERS` does both. Use a path without spaces. The open-source tools (decomp-toolkit, objdiff, binutils) are
downloaded from their own projects on the first run. The build ends with a check that `main.dol` is identical to the original.

## Folders
| Folder | What |
|---|---|
| `src/game` | the game's own code by area: engine, race1, race2, story, menu. Active functions match; functions inside `#if 0` are drafts |
| `src/lib` | library functions without a known source |
| `src_hand` | one file per matching function. Edit here, not in `src` |
| `src_hand/units` | source files kept as a whole |
| `src_hand/unfinished` | functions that work the same but do not compile to exactly the same code yet |
| `include/wb` | structures and types, one header per area |
| `libs` | Nintendo, compiler and Bluetooth libraries from other public decompilations: see [CREDITS.md](CREDITS.md) and `docs/EXTERNAL_LIBRARIES.md` |
| `libs/parts` | small files made by `tools/wb/lib_parts.py` that let several library sources share one range. Do not edit |
| `docs` | function list with names and evidence (`functions.csv`), notes per area (`regions`), how to match (`MATCHING.md`, `PATTERNS.md`), structures (`STRUCTURES.md`) |
| `config/RYOEA4` | names and addresses (`symbols.txt`), file borders (`splits.txt`), which source each library file uses |
| `tools/wb` | the tools made for this project |

## Documentation

| Document | What is in it |
|---|---|
| [MATCHING.md](docs/MATCHING.md) | how to match a function, step by step |
| [PATTERNS.md](docs/PATTERNS.md) | what the compiler does with different ways of writing the same thing; the functions still open |
| [STRUCTURES.md](docs/STRUCTURES.md) | the most important data structures |
| [GAME_FACTS.md](docs/GAME_FACTS.md) | what was learned about cards, races, story and saved data |
| [LIVE_TESTS.md](docs/LIVE_TESTS.md) | how names were checked in the running game |
| [EXTERNAL_LIBRARIES.md](docs/EXTERNAL_LIBRARIES.md) | where the library code comes from |
| [ASSEMBLY.md](docs/ASSEMBLY.md) | the functions that are written as assembly |
| [functions.csv](docs/functions.csv) | every function with its name, address, evidence and purpose |

Some tools in `tools/wb`, among them `rebuild_src.sh`, use working data in `build/work` and extra programs that are not part of the
repository. You do not need them for a build.

## What is not certain
- Names of the game's own functions are descriptions of what the code does, not Konami's names. `functions.csv` gives the evidence and how sure each is.
- File borders and file names of the game's own code are suggestions.
- Data (tables, texts, vtables) still comes from your copy of the game.
- Compiler: GC/3.0a5.2 fits best. The exact version Konami used is not known.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). In short: no leaked material, no game files, and give credit.

## Credits

This project stands on the work of other people, above all the Wii Sports ([ogws](https://github.com/doldecomp/ogws)),
Wii Menu ([wii-ipl](https://github.com/koopthekoopa/wii-ipl)), Super Mario Galaxy ([Petari](https://github.com/SMGCommunity/Petari)) and
Mario Kart Wii ([mkw](https://github.com/doldecomp/mkw)) decompilations, and [decomp-toolkit](https://github.com/encounter/decomp-toolkit).
**[CREDITS.md](CREDITS.md) lists everyone, with licences.** The layout of this page follows the
[Tag Force 5 decompilation](https://github.com/angelof-exe/ygo-tf-5-decomp).

## Licence

The work of this project's contributors is under the [MIT licence](LICENSE). It does not cover:
- the code in `libs` and the build system, which keep their own licences ([CREDITS.md](CREDITS.md))
- the original game, its logo and its names, which belong to Konami, Nintendo and others ([LEGAL.md](LEGAL.md))

## Legal

*Yu-Gi-Oh! 5D's Wheelie Breakers* and its logo belong to Konami and its licensors; the Wii libraries belong to Nintendo and others. No game files are included, apart from the logo at the top of this page.
Full text: [LEGAL.md](LEGAL.md). Licences of the code in `libs`: [CREDITS.md](CREDITS.md).
