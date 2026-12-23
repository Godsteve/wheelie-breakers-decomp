# Library code from other projects

Every library source in `libs` comes from a public decompilation whose licence allows its use. Who made what: [CREDITS.md](../CREDITS.md).

| Folder | Project | Licence | Used for |
|---|---|---|---|
| `libs/ogws` | doldecomp/ogws (Wii Sports) | CC0 1.0 | NW4R, EGG, system library, C runtime |
| `libs/ipl` | koopthekoopa/wii-ipl (Wii Menu) | CC0 1.0, Bluetooth part Apache 2.0 | system library, NW4R, C library, debugger, Mii library, Bluetooth |
| `libs/petari` | SMGCommunity/Petari (Super Mario Galaxy) | CC0 1.0 | Wii Remote library, C library, operating system parts, layout library |
| `libs/mkw` | doldecomp/mkw (Mario Kart Wii) | CC0 1.0 | NW4R file streams, mathematics |

Only the files the build needs are kept, together with each project's licence, README and `NOTICE` files.

## Rule for new code
- Use a source only if its licence is stated and allows it, and add it to `CREDITS.md`.
- Never use leaked or confidential source, not even to look something up. A function without a public source is worked out from the game's own machine code.

## Tools
Steps 1 to 3 need the complete project, not only the files kept here: put a fresh copy of it into `libs` first.

1. `tools/wb/test_ext.py PROJECT [SETTING ...]` compiles every file of a project and compares it with the game
2. `tools/wb/ext_pick.py` picks one setting per file and names the matches
3. `tools/wb/lib_apply.py [--write]` chooses the best source for every library file
4. `tools/wb/lib_parts.py [--write]` lets several sources share one address range and writes the small files in `libs/parts`. Run it after step 3
   and before `rebuild_src.sh`
