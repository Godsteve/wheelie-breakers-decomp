# Matching a function by hand

Compiler: `GC/3.0a5.2`. Settings: see `FL` in `tools/wb/draft.py`. More patterns: [PATTERNS.md](PATTERNS.md).

    python tools/wb/try.py list race1 60 100 400     open functions scoring 60-100 %, up to 400 bytes
    python tools/wb/try.py start 8004DBEC            copy the draft to build/work/try/8004DBEC.c, show it and the differences
    python tools/wb/try.py 8004DBEC                  compile and compare again (-q = score only)

An exact match is saved to `src_hand/ADDR.c` by the tool. Never copy a file there yourself.
"Exact" means every instruction, and every call, variable and constant points to the right place.
On Windows set `PYTHONUTF8=1`.

## Rules
- Real C or C++ only (the original is C++): no inline assembly, no tricks that only force registers if a natural form exists.
- Use names that say something (`self`, `racer`, `i`) instead of `arg0`, `temp_r3`, when you understand the code.
- Do not change shared files (headers, symbols, other functions). Declare what you need inside the file.
- The file has one function with the exact name from `config/RYOEA4/symbols.txt`.

## Patterns that fix most near misses
| Original shows | Write |
|---|---|
| an extra `li r4, 1` / `li r5, 0` before a `bl` | the call has more arguments: declare the function with them |
| our build loads an argument the original does not | the called function takes fewer arguments |
| `mulli r0, r4, 6` then `slwi r0, r0, 2` | a two-dimensional array: `Anm *anms[N][6]`, `self->anms[i][2]` |
| pointer steps of the wrong size (`addi r30, r30, 0x140` for `4`) | m2c wrote `p += 4` in bytes: index an array with `i`, or step a `s32 *` |
| same instructions, two saved registers swapped (r29/r30) | change the order in which variables are declared or first set; loop counter in the `for` |
| `clrlwi`/`extsh`/`extsb` missing or extra | variable or parameter must be `u8`/`s16`/`s8`, or must not be |
| `cmplwi` against `cmpwi` | unsigned against signed; pointer compare is `cmplwi` |
| `mtctr`/`bdnz` or an unrolled copy of the body | a plain `for` with a constant count |
| test at the bottom with a `b` into it | `for`/`while`; without the `b` it is `do while` or a constant first test |
| `beq; bge; cmpwi; bge; b` chains | `switch`; cases in source order, even empty ones |
| `cntlzw; srwi 5` | `x == 0` used as a value; `neg; or; srwi 31` is `x != 0` |
| one shared exit against several `blr` | `return` inside branches against a result variable |
| `fmadds`/`fmsubs` operand order | swap the factors or the order of the sum |
| load in another place | read the field into a local first, or stop doing that |
| float loads in another order | constants are written in source order: write literals (`0.5f`), not `lbl_803B...` |
| 64-bit store/load of a struct copy (`lwz lwz stw stw`) | assign whole structs (`Vec3f a = b;`) |

## Virtual calls (`lwz r12, vt(obj)`, `lwz r12, slot(r12)`, `mtctr r12`, `bctrl`)
C function pointers give another register, so write the real thing. Working example (800F45A4):

    #pragma cplusplus on
    class LwTaskObj {
    public:
        s32 state; s32 priority; LwTaskObj *next; LwTaskObj *prev;   // fields before the vtable pointer
        virtual ~LwTaskObj();                                        // slot 0x08
        virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    };
    extern "C" s32 CGPOverTask_WaitLoad(LwTaskObj *self) {
        self->f1C();
        return 0;
    }
    #pragma cplusplus reset

- The first virtual function is slot 0x08 (0x00 and 0x04 are type information). Name slots `fXX` by their offset, or by meaning.
- The vtable pointer sits after the fields of the class that first declares a virtual function (`CLwTask`: at 0x10).
- Declare called C functions `extern "C"`. `delete obj` gives the null test plus a call of slot 0x08 with argument 1.
- The same `#pragma` may be used wherever the original clearly is C++ (constructors, `delete`, references).

## Settings that differ per file
The original was not built with one setting everywhere. These `#pragma`s are allowed at the top of a file when the assembly shows it:
- `use_lmw_stmw off`: the function calls `_savegpr_NN` / `_restgpr_NN` instead of `stmw` / `lmw`.
- `pool_strings on`: several strings share one base register.
- `dont_inline off` with `inline_depth(8)` (and `always_inline on`) plus `static inline` helpers: a small helper was built into the function.
- `use_lmw_stmw on`, `readonly_strings on`: the same kind of file setting, switched the other way. `push` / `pop` around them is fine.

Not allowed: `opt_common_subs off` and other switches that turn off one optimisation. `8001415C` matches only that way, so it still counts as open.
`volatile` is allowed only for hardware registers, for variables the NW4R library itself declares volatile, and for the data two sound driver threads share (see [Library code](PATTERNS.md#library-code)).

## Paired-single code (psq_l, psq_st, ps_add, ps_sub, ps_muls0, ps_madd, ps_sum0)
This is not hand-written assembly in the game's functions. It is Nintendo's inline vector library (NW4R math), built into them.
Write normal C++ with `include/wb/nw4r_vec3.h`; the assembly lives only in that header.
```c
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED          /* leave out for the plain form */
#include "wb/nw4r_vec3.h"
extern "C" { ... self->force += *force; ... }
#pragma cplusplus reset
```
- Which form: `psq_l f0,a; psq_l f1,b; ps_add f2` = WB_VEC3_REVERSED (most of the game); `psq_l f2,a; psq_l f1,b; ps_add f0` = plain. A few functions seem to use both.
- Map: ps_add = `+` / `+=` / VEC3Add; ps_sub = `-` / `-=` / VEC3Sub; ps_muls0 = `*` / `/` with a float / VEC3Scale; ps_mul, ps_madd, ps_sum0 = VEC3Dot / VEC3LenSq; ps_madds0 = VEC3Lerp.
- A result that goes through the stack and is copied with three lfs / stfs is an operator returning a VEC3 by value, then assigned.
- `psq_st f31, X(r1), 0, qr0` at the start of a function only saves a register. It is not vector code.
- Solved examples: 8005BF48, 80021AD4 (plain), 80066F84, 80066FA8 (reversed). Close: 8006B28C (float registers of `/=`), 8009F538 (order of the memcpy arguments against the subtraction).
- If the header lacks a function or a variant, add the variant to the header; do not put assembly into the game function itself.

## The setting `-ipa file`
The game was very probably compiled with `-ipa file` (whole-file analysis). With it the plain vector header matches in most files
and WB_VEC3_REVERSED is not needed. Put this comment on the first line of a file in src_hand and all tools and the build use it:

    /* wb-flags: -ipa file */

Such a function gets its own file. Try it first for vector code and for near misses that differ only in registers.

## If the build stands still
Functions with `#pragma always_inline on` and `inline_depth(8)` in one file can be pasted into each other without end, and the compiler never finishes
(first seen in `middleware_particle_bpc_loader`). `tools/wb/match.py` stops the compiler after 45 seconds and prints `TIMEOUT`; `make_src.py` then gives
each of those functions its own file. One such line in the log is normal.
After a size change in `symbols.txt` (functions merged or split) change `docs/functions.csv` too, or `make_src.py` stops with a KeyError.

## The neighbours in the file count
The compiler numbers its temporary values through the whole file, so a function can come out differently behind other functions than alone.
80039568 matches only behind its real neighbours (instruction order of one `addi`); an empty function in front is not enough.
- `python tools/wb/try.py ADDR -c` compiles behind 1, 2, 3, 5, 8, 16 ... solved functions of the same file and shows the best. An exact one is saved with the comment `wb-in-file`.
- `WB_CTX=0 python tools/wb/permute.py ADDR 0 30 2` searches with the first of these prefixes (1, 2 ... for longer ones).
- `python tools/wb/in_file.py ADDR=FILE` tests more surroundings, also functions behind it.
- `python tools/wb/sweep.py ADDR --quick --cc GC/3.0a5.2,GC/3.0a5,GC/2.7` tries compiler versions and settings. For the game's own code about 180 settings changed nothing.

Settings of a whole library file go into a comment on the first lines (library functions only, and only when it is the plausible setting of the whole original file, so also try it on its neighbours):

    /* wb-flags: -sdata 0 -sdata2 0 */
    /* wb-cc: GC/3.0a5 */

### Whole files (`src_hand/units`)
Where functions only match together, or where the real library file is known, one file covers a range: first line `/* wb-unit: FIRST LAST */` (addresses of its first
and last function). `wb-raw` in a comment = nothing is put in front of it (library files with their own headers). Do not keep `src_hand/ADDR.c` for addresses in such a range.
`wb-name: NAME.cpp` = the compiler sees this file name. Functions in an unnamed namespace carry it in their own name.
`check_hand.py` without arguments checks these files too.
- The first function of a file that is not empty is arranged differently from the later ones: retry every near miss that stands alone behind a real neighbour.
- Static initialisers are named after the file by the compiler (`__sinit_\NAME_cpp`). `make_src.py` gives such a file the right name.
- A name that exists twice, or `scope:local` for a function that other files use, makes dtk write NAME_ADDRESS: the function then never counts. Give it a unique name and remove `scope:local`.
- `block_relocations` in `config.yml` lists numbers that only look like addresses.
- Library files with a function that matches only in the version of `src_hand` are split by `lib_parts.py --write` (run it before `rebuild_src.sh` after adding such a version).
- `rebuild_src.sh` removes the old `main.dol` first, because a failed link would otherwise leave it in place and the check would still pass.
