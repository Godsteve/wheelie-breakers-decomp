# Compiler patterns

What the machine code shows, what to write in C or C++ so that the compiler makes the same code, and an example address.
Read [MATCHING.md](MATCHING.md) first: it explains the tools, the rules and the most common near misses. Structures are in [STRUCTURES.md](STRUCTURES.md).

Contents:
[Registers and declaration order](#registers-and-declaration-order) -
[Loops](#loops) -
[Conditions](#conditions) -
[Switch](#switch) -
[Integers and types](#integers-and-types) -
[Loads and stores](#loads-and-stores) -
[Arrays and tables](#arrays-and-tables) -
[Floats and constants](#floats-and-constants) -
[Inline functions](#inline-functions) -
[Classes and virtual calls](#classes-and-virtual-calls) -
[Structs by value](#structs-by-value) -
[Vector and matrix code](#vector-and-matrix-code) -
[Strings and data pools](#strings-and-data-pools) -
[Recurring functions of the game](#recurring-functions-of-the-game) -
[Order inside the file](#order-inside-the-file) -
[File settings](#file-settings) -
[Library code](#library-code) -
[Still open](#still-open)

## Registers and declaration order

The most common near miss: every instruction is right, but two registers are swapped.

- **Order of declarations.** Locals that live across calls get saved registers in declaration order. In plain functions the one declared first gets the highest register, starting at r31 (800165B0, 80073B08); the same holds for f32 locals from f31 down (80064A38). Locals of inner blocks and of inlined helpers follow other rules, so when a swap remains, try the other order too (800E4A50, 800C80B8).
- **How saved registers are chosen.** A value takes the lowest register that is already in use and free at that point. If none is free, a new one is opened from r31 downward. Values are treated in this order: those that live nearly everywhere, then variables of inlined helpers, then loop pointers and moved-out constants, then locals of the function, then locals of inner blocks. This leads to two rules (80034850, 80034EC0):
  - a value sits in too low a register: move its code into a `static inline` helper;
  - a value sits in too high a register: write the helper out in the function.
- **One counter per loop.** r29 and r30 swapped in a function with several loops: give every loop its own `s32 i`, best as `for (s32 i = 0; ...)` in C++ mode, and every use its own variable (800E7A28, 800EDA7C, 8011C5E4, 80107BF8). Some functions need the opposite, one shared counter at function level (8005BF6C, 800FF50C).
- **Nested loops.** Declare both counters in the block of the outer loop; `s32 i, j` or `s32 j, i` decides (80047C58, 800491C8).
- **Function level or block level.** Move one declaration to the top of the function, or into the block where it is used. `const char *name` at function level (800DD500), locals shared by several `switch` cases at function level (80035760), locals of one case in a block of that case (800A1F68).
- **Declaration and first value apart.** `T x; ... x = expr;` can give other registers than `T x = expr;` (800FC958, 800EBDB4). `s32 ownCount; s32 count = 1; ownCount = 1;` swaps the registers without moving the two `li` (801097DC).
- **Constants with a first value.** `const s32 pad = ...; PadManager *const pads = ...; s32 running = 1;` get r31, r30, r29 in this order (800F1328, 800FD3E8). `T *const p` on local pointers has the same kind of effect (801D49D4, 80069C10).
- **Local copy of a parameter.** A second local for a parameter changes its saved register (80024DD8). Using the parameter itself again as a later flag keeps one register (80034EC0).
- **Copy of a global.** `mr r3, r31` after a call that came between: the global was copied to a local first, `GameData *gameData = gGameData; g(gameData, f(x));` (800A9574).
- **One-element arrays and small holder structs.** A value that ranks below the plain locals can be written as `void *layouts[1]` or as the only field of a small struct (8011D5DC, 801101C4, 800CA0C4, 8009FD84, 800CF444). It gives the right registers, but it is not proven that the original looked like that. Try it after the other forms.
- **A gap in the argument registers** (r3, r5 used, r4 never set) means the function has one more parameter that is not used or only passed on (80064754).
- **r3 is avoided at the end of a function**, r4 is used for addresses: r3 still holds a call result, so the function returns it (8001BAD0).
- **Expression written twice.** Sometimes the original writes the same expression twice where a local looks natural (800274C8), and sometimes the other way round: `u32 bit = 1 << i;` as a local gives the two tests one register (800D77D8, 801097DC).
- **Stack order.** Named locals come first, the first declared at the highest address. Temporaries follow downward in call order, locals of inlined functions are lowest. The place of a vector on the stack tells whether it was named or a temporary (8006D0F4, 800568C4, 8003C050).

## Loops

- `mtctr`, `bdnz`, or a body repeated 2 to 8 times: a plain `for` with a constant count.
- **Pointer that starts at `addi rN, self, offset`** and small displacements inside the loop: `Part *part = &self->parts[i];` in the loop body. Writing `self->parts[i].x` keeps the large offset in the loads (800CDBB8, 800D1C80).
- **Pointer and counter swapped**: write the pointer explicitly, `for (i = 0, p = arr; i < N; i++, p++)`. The order in the last part is the order of the two `addi` at the end (80060BE4 has one order, 800612AC the other).
- **Offset kept in a register** (`li r4, 0`, `lwzx` or `add` each turn) instead of a moving pointer: `((T *)((u8 *)self + i * 4))->field` (80032188), or an unsigned index (8001A08C).
- **Loop that runs once.** `li r31, 0` or a table address is set before a null test, a zero is kept in a saved register, or an address is built with `addi` where a direct load would do, and no loop is visible: `for (i = 0; i < 1; i++)` over an array of one element (80089B90, 8007E6A0, 800BB270, 800AC008). Common in the display and HUD classes.
- **`lwz; cmpwi; beqlr; b`**: `for (;;) { if (p->next == NULL) return; p = p->next; }`.
- Test at the top and `b` back to it: `for (;;) { if (...) break; ... }`; a normal condition moves the test to the bottom.
- `for (j = start; j < last + 1; j++)` gives the 8 times unrolled loop with overflow checks (80073B08) and moves `last + 1` out of the loop (8002105C). `j <= last` does neither.
- A loop whose limit is read from memory each time is not unrolled. A local count (`s32 count = self->count;`) gives an `mtctr` loop (800D110C).
- A counter of type `s16` or `u8` changes the code: `for (s16 i = 0; i < 4; i++)` is unrolled with direct offsets (8005BF6C); a `u8` index keeps `li`, `mulli`, `addi` in every turn.
- `*out++ = i` with a local count gives an `mtctr` loop with a moving pointer (80038528).
- `out->arr[count] = v; count++;` gives moving pointers, `out->arr[count++] = v;` gives `stwx` (800AF260).
- Two counters in one loop, `for (s32 i = 0, button = 2; ...; i++, button++)`, are real source (800FA85C).
- Bit test unrolled five times: `s32 word = i / 32 + 2; if ((1 << (i - word * 32)) & bits[word])` (800B4680).
- An early return inside an unrolled loop comes from a small inline function with that loop (80055A54).
- `rays++; continue;` plus another `rays++` at the end of the body gives the `addi` twice (8006B3BC).

## Conditions

- `blt next; blr` or `b end`: early return, `if (slot < 0 || slot >= n) return;`. A direct branch: nested `if (a && b) { ... }`.
- `bne +8; b end` for two tests: `if (!a || !b) return;` (8006C318). Two separate `if` lines give plain branches (80047C58).
- `cmpwi; beq; beq` on one compare: the null test is written twice. In C++ this is `if (p != NULL) { delete p; p = NULL; }`.
- The same condition can really stand twice in the original (800F5DE0).
- `cntlzw; srwi 5`: `x == 0` as a value. `neg; or; srwi 31`: `x != 0`. `xori; cntlzw; slw; srwi 31`: unsigned `x > constant`. `neg; andc; srwi`: signed `x > 0`.
- `s32 on = 0; if (a == 1) on = 1;` keeps the branch, `a == 1 ? 1 : 0` does not (8004DFC0, 80048810). A default value followed by an `if` is common: `f32 x = 1.0f; if (wide) x = 0.75f;` (800452A8).
- `x == 2 ? 1 : 2` gives `nor; srawi 31; addi 2` (8004D520).
- `!flag ? B : A` swaps the two arms of a ternary compared with `flag ? A : B` (800D65E4).
- `subi; cmplwi` range test: `x == 1 || x == 2 || x == 3`. Two compares: `x >= 1 && x <= 3` (800E9D64, 800A1F68, 8001A08C). `x != 16 && x != 17` stays two compares (800950BC).
- `A && (B || C)` in one `if` first makes a 0 or 1 in a register, nested `if`s do not (8009B820).
- `li r0, 1; b; li r0, 0; cmpwi r0, 0`: the test is an inline function that returns a flag (80061794). In such helpers `if (ready) { ... } else return 0;` and `if (!ready) return 0;` order the blocks differently.
- `(result | f()) != 0` gives `or; neg; or; srwi 31` (8006D0F4).
- The order of the two registers in `cmpw`, `subf` and `mullw` follows the source: swap the two sides, or load the first one into a local (80096530, 8010AA10, 800434BC).
- `if (cursor > n - 1) cursor %= n; else if (cursor < 0) cursor += n;` is the usual wrap of a menu cursor.
- `if ((x -= y) <= 0)` gives `subf; extsh.; sth` on an `s16` field.
- A dead `b` followed by a store that is never reached: the source tests a field it has just set, `self->type = 0; if (self->type == 0) a = 0; else a = 255;` (800470B4).
- A dead `if (a < b) { f32 gain = a - b; }` leaves a lone `fcmpo` (800BC740).

## Switch

- **First compare of the tree**: the compiler starts at the middle of the sorted case labels, and labels that do nothing count too. If the first compare is wrong, an empty label is missing, for example `case 0: break;` (80106E88) or one above the highest working case (80088F78, 80096954).
- An empty `case N: break;` placed last stays in the tree (800BE458, 800B50FC); in other places it can be dropped.
- `cmpwi; beq L; b end; L:` where an `if` would give one `bne`: a `switch` with one case (800DB5D0, 800CA690, 800D64F4), also inside an `if` (80031B00).
- `cmpwi 0; beq A; b B`: `switch (x) { case 0: A; break; default: B; }` (800DC67C).
- **Jump table with few working cases**: write the working labels together plus an empty `case 0: break;` and nothing else: `case 0: break; case 6: case 8: case 16: f(); break;`. All idle labels written out give a compare chain instead (80015E20, 80015F40, 80015B24).
- A table entry that points into the middle of another case is an extra case label with fall-through (80082E5C).
- `case 1: case 3: ...; case 2: default: ...` is the usual form for the place on a split screen (800C7380, 80105924, 800E2800).
- Load a value that all cases use into a local before the `switch` (8007621C). A local for the tested value keeps it in r3 (8003ECD4).
- Locals of a long `switch`: declare the same names at the start of every `case N: { }` block (800B0194), or once at function level (80035760, 8014FAE4).

## Integers and types

- `cmplwi` against `cmpwi`: unsigned against signed. A `u8` against a number is `cmplwi`; `(s32)flag == 1` gives `cmpwi` (800CA690). A character: `(u8)text[i] != 0x20u` for `cmplwi` (800EF27C), `(s32)text[0] == '/'` for `cmpwi` (8011F580).
- `clrlwi` or `extsh` just before a call: the parameter is `u8` or `s16` but the variable is wider. An `extsh r5, r3` on a result: the function is declared `s32` (800A3A90). If it appears too late or too early, change the type of the local (800491C8).
- `clrlslwi` for an index: the parameter is `u8`.
- `u32 x == 0xFFFFFFFF` gives `addis; cmplwi 0xffff`, signed `-1` gives `cmpwi -1`.
- `lis; addi 0xFFFF` for a store of -1: the field is `u16`. `li -1`: `s16` (80093B48).
- `rlwinm r0, r0, 27, 24, 31` when a test result is stored: the field is `u8`. `srwi r0, r0, 5`: the field or the helper's result is `bool` or `s8` (80014428, 801112B0).
- `cmplw` between two test results: two C++ `bool` values, `(a == 0) == (b == 0)` (800AFA5C).
- `addic; addze` or a call with two registers for one value: 64-bit times. `OSTime` sums are `sum += now - prev; prev = now;` (8011EBC8). A field that holds a time is one 64-bit field.
- A signed remainder: `% 2` gives `srwi; clrlwi; xor; subf`, `% 4` gives `slwi 30; srwi; subf; rotlwi`, `% 3` and `% 5` give `mulhw`.
- `count * sizeof(Struct12)` gives `mulli 12`, `count * 3 * 4` gives `slwi; subf; slwi`.
- `total = a + b; total = size + total;` keeps the order of the sum; in one expression the compiler reorders it (801F2910). `x = x + (n * 4 + 12)` against `x + n * 4 + 12` changes the operands of `add`.
- `s32 tail = strlen(name) - 3; name + tail` gives `addi` then `add` (8004FF30, 8010D394); `&name[strlen(name) - 3]` adds first.
- `x |= 0x3800; x |= 0x40000;` as two statements gives `ori` then `oris`, one constant gives the reverse (8009669C).
- `mask = 1 << n; mask = ~mask;` in two statements for `slw; nor` (800FA04C); `x & ~(1 << n)` in one gives `andc`.
- `(u8)(flag & ~1) | v` gives `rlwinm 24, 30`.
- A byte pair swap written as `((v >> 8) & 0xFF) | ((v << 8) & 0xFF00)` and stored to a `u16` becomes `sthbrx`.
- `x < 0 ? -x : x` becomes the form without a branch.
- `*(u32 *)0x800000F8 / 4` is the timer clock; ticks to seconds is a signed 64-bit division by it.

## Loads and stores

- **`const` on pointer parameters** decides whether loads may move above stores. With `const T *` the compiler loads early and all at once; without it loads and stores alternate and fields are read again. Try this first when only the order of loads differs (80062938, 80063140, 800203F4, 8009F538, 800B1450).
- The same for tables: `extern const T table[]` lets a load move above stores and be reused, without `const` it is loaded again after a call (800F3B2C, 800A47B4).
- **Local first.** Read a field into a local before a call, a test or another load when the original loads it early; use the field directly when the original loads it again. `slot = GetActiveSlot(); slot->x = v;` calls first, `GetActiveSlot()->x = v;` works out `v` first (800DC67C).
- `size = f(); self->size = size; alloc(size);` gives `stw; mr r30, r3`.
- `id = self->next++; entry->id = id;` puts the store of the entry after the counter.
- Two arguments that are both calls are worked out from right to left (800B17E0). Use locals for another order.
- `a.x = a.y = a.z = v` stores z, y, x. Three statements store x, y, z. `x = 0.75f; y = z = 1.0f;` gives z, x, y, the usual wide-screen scale (800CD970, 800D5598).
- `a[0] = a[1] = 0;` stores `[1]` first.
- `lha; cmpwi; sth`: the value was read into a local, tested and stored once (80093B48).
- `lwz r0; ...; extsb` after a store: the source tests the field again, not the local (80112034).
- A static local variable stays in its register across stores through a float pointer, an `extern` one is loaded again (8002BF34).
- Two variables or globals that are loaded in one order but sit in registers in the other: declare them in register order and assign them in load order (800D6B48).
- `memcpy(&vec, src, sizeof(vec))` calls in the story code are real calls. An assignment would copy in place (800A1ACC).
- `sum = sum * t / 2.0f; return sum;` against `return sum * t / 2.0f;` in an inline function changes the register of the result in the caller (8001F74C).

## Arrays and tables

- `mulli r0, r4, 6; addi; slwi 2`: a flat array, `anims[button * 6 + k]`. `mulli 0x18`: a real `[N][6]` array.
- `add base, plate` and then `add row`: `rowAnm[plate][row * 8]` with a flat second index (8008F004, 8008F110). Three real dimensions add in another order (800E64B4).
- `li r4, 4` with displacement 0x48 where `li r4, 0` with 0x4C is expected: the index was put in a local first, `s32 index = i * 7 + 1;` (80089570, 80087A5C, 800C50F0).
- `add r30, r3, r0` and later two loads through r30: `Anm **anm = &self->anims[index];` with `*anm` used each time (8008B59C). Writing the index twice makes two adds.
- `cups[cup].rank[i]` with a row struct keeps the base outside the loop and adds the index separately (800950BC).
- `*(array + count - 1)` and `array[count - 1]` differ in the order of `slwi` and `addi` (8005E2C8).
- Neighbour element in a loop, `obstacles[i - 1]`: the compiler calculates `(i - 1) * size` again unless the offset is a signed number of its own (8005750C).
- `s32 table[4] = {2, 6, 10, 14};` copies the table to the stack at the place of the declaration. Put the declaration where the copy stands, if needed in an inner block (800CEA60, 8012107C).
- A copy loop with `lwzu/stwu` and `mtctr`: assignment of a struct that holds an array, or a local copy of a constant table (80087D74, 800D6B48).
- `const s32 ids[3]` stays in registers, a struct with three `s32` is stored on the stack (8008CD8C).
- Assigning a struct with one `s16[25]` array gives `lhz lhz sth sth` pairs. Single `s16` fields give `lha`.

## Floats and constants

- `x / 2.0f` becomes a multiplication by 0.5 with the value first; `x * 0.5f` puts the constant first. In centred text, `pos - width / 2.0f` gives `fnmsubs f1, width, half, pos` (8004E590, 8001C510, 800D4A6C, 800EEE50).
- `if (f)` compares value, zero; `f != 0.0f` compares zero, value (8003093C). `0.0f <= x` and `x >= 0.0f` also swap the operands (8002BB70), as does `-1.0f != x[i]` (80020C00).
- `fcmpo; blelr` without `cror`: `if (!(x > 0.0f)) break;`. `x <= 0.0f` gives `cror` (80063E54, 800337BC).
- `fcmpo; cror; mfcr; rlwinm`: the result of a float compare is used as a value, often `return self->x >= 3.0f;` in an inline function (80055298, 800C5674).
- Components loaded x, y, z into f2, f1, f0: declare the locals in reverse, `f32 z; f32 y; f32 x;`, then assign x, y, z (800995B8, 80027394).
- Long expressions: declare the floats without values, then assign them in the order in which their registers are first used (8002BD28). `transfer = a * b; transfer /= base;` differs from one expression.
- `y += -0.5f` gives `fadds`, `y -= 0.5f` gives `fsubs` (800D4804). `steer + steer - x` gives `fadds; fsubs`, `2.0f * steer - x` gives `fmsubs` (8005750C).
- `x += a; x += b;` on a local gives `fmadds` into the same register (80059ADC). `length += distance;` as its own statement gives `fadds f1, f31` (80065EA4).
- A constant kept in a local without `const` is not folded: `f32 scale = 0.1f;` (80050C8C), `f32 k = -1.0f;` (8002EFBC), limits of a clamp (8002BB70). A literal is.
- `li N` followed by a conversion to float although the value is constant: it went through an `s32` local, `s32 frame = 0; Anm_SetFrame(anm, frame);` (800BC04C, 800C6BF4, 8009CF54).
- `frsp` on a value that is already single: it was stored in a field and read again by the next statement (8002B0C8), or stored through a by-value parameter (80027394). `y = x` after `x = f()` gives one too when `f` returns a `double`.
- `(s32)(f32)floor(x)` gives `frsp; fctiwz` (800C58E0). `floor` and `ceil` return `double`.
- `u8 alpha = expr;` as a local gives `lwz r0; clrlwi`, the expression as an argument loads into the argument register (800EBF3C).
- Two `1.0f` loads before `SoundManager_Play`: the volume is `extern const f32 lbl_803B2FA8` from another file, the pitch is the literal `1.0f`. Two literals give one load and `fmr`.
- Write literals. The compiler places constants in the order of the source.
- Angles: `DegToRad(d)` is `3.1415927f * d / 180.0f` and `CosRad(r)` is `CosFIdx(r * (256.0f / (2.0f * 3.1415927f)))`, both as small inline functions (800568C4, 8008522C). The factor 40.743664 is 256 / (2 pi): the input is radians.
- `FAbs` is the library's inline version, `__fabsf` is the compiler's; they give different registers and a different order of evaluation (8005750C, 80068AAC, 80059ADC).
- A clamp has several forms: three returns (80066FCC), an output pointer that is written in every branch (8001A08C), nested `?:` (801BE7AC).
- `fmr` copies of one constant: an inline helper changes its own `f32` parameter (`c *= v; return d * k - c;`).
- An uninitialised group of floats, `f32 pitch, volume, pan;`, gets its registers from the declaration order (80212308).
- `fp_contract off`: `fmuls` and `fadds` stay separate. It is the setting of most libraries; the game's own code uses `fmadds`. An inline function around a product has the same effect in one place (8006EA70).

## Inline functions

The original was built with automatic inlining. In this project a helper must be written `static inline`, with these lines on top of the file:

```c
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
```

- **Getter.** A field or global read through a small getter gets another register or load order than a direct read: `GetRacerCount(race)` (8004DFC0), `GameData_GetPlayer(gGameData)` (800A7170, 800BE8F8), `GetCurve(self)` (80054C88), `GetMonsterInfo(self)` (80034850).
- **Loop in a helper.** Pointer and counter swapped in a small loop: put the loop with its own locals into a helper (800AF73C, 80035760, 800E6194), or, if it is in a helper, write it out (80042DD4, 800EF27C).
- **Helper called for each case.** Long switches with the same few lines in each case: two or three helpers give the whole function (80121B4C, 800C50F0).
- **Parameters.** The way a value enters the helper matters: `s32 &i` for a counter of the caller (800C2328, 800E5680), `const s32 &i` (8008206C), a result through a reference (800C5F54), the object instead of a loaded field (80042DD4), `u32` instead of `s32` for an index (80083B2C, 8007EB48).
- **Last part of a function.** If only one saved register differs in a long function, move its last block or one loop into a helper (800D7D60, 801BE16C).
- **An argument that is read from memory** is loaded once before the inlined body. If the original loads it in every turn, pass the pointer or write the code in place (800B0194).
- **Recursion.** The compiler builds a function into itself several levels deep. Write `F1` calling `F`, `F2` calling `F1` and so on: three levels for the task lists, four for `MemTree_FindEnd` (80015C88).
- **Helper stays a call** although the settings are right: `inline_depth(8)` is missing (80091F74), or it holds a `return` inside a loop (library files: `-inline auto,level=8`).
- **`do { ... } while (0)`** with `break` gives the body of a helper without inlining. A macro with a local index can differ from a function (800EA818).
- With `-ipa file` the last state of `dont_inline`, `auto_inline` and `always_inline` in a file counts for the whole file.
- Two or three levels of one-line wrappers can be real (8005BF6C): each level moves the inner variables one place.

## Classes and virtual calls

- `lwz r12, 0(r3); lwz r12, N(r12); mtctr r12; bctrl` with r12 for both loads: a C++ virtual call. See the example in [MATCHING.md](MATCHING.md). C function pointers use other registers.
- The first virtual function is slot 0x08. Fields declared before it stand before the table pointer (0x10 in `CLwTask`).
- `cmpwi; beq; beq; li r4, 1` and slot 0x08: `if (child != NULL) { delete child; child = NULL; }` on a class with a virtual destructor (800F7C18). For script objects: `obj->Release();` and then the delete, with the pointer cleared twice (8009FAFC).
- `delete[]`: two null tests and `operator_delete_array((u8 *)p - 0x10)`. `new[]` of objects: `__construct_new_array(operator_new_array(n * size + 0x10), ...)` (800CC56C, 800EB2C0).
- `new` in C: `p = operator_new(size, 0); if (p != NULL) p = X_ctor(p); self->p = p;` with a local. Assigning to the field first adds a store and a load (800DB880). An inline `X_New(...)` works out all arguments before the allocation, code written in place after it (8009E900, 8012107C).
- Destructor in C: set the virtual table, `if (self->x) { X_dtor(self->x, 1); self->x = NULL; }` for each member, then the base destructor with 0 and `if (flag > 0) __dl__FPv(self);`. The flag is an `s16`. A constructor or destructor returns `self`.
- Virtual tables: `extern void *__vt__X[];` without a size gives `lis; addi`. A single `extern` variable gives a small-data access.
- `bl __ptmf_scall`: a call through a pointer to a member function, `s32 (ScreenTask::*initFunc)();` and `(self->*self->initFunc)()` (800F7C18, 800A0160). `__ptmf_test` is `if (func)`. Assign real `&Class::Func` values (800F7A34).
- An extra frame with `__unexpected` and an endless branch: the function or an inlined one has `throw()` (80013958, 80013D38).
- `crclr cr1eq` before a call: the function has `...` parameters (`sprintf`, `nw4r::db::Panic`).
- A class with an empty user constructor, `Mtx34() {}`, is built in place when a function returns it; without one it is copied (8009E150). A user copy constructor or `operator=` copies member by member (8001C69C, 8004EA84, 8008F4C4).
- `CMtx34 : MTX34` with a constructor and a destructor that call the library: functions that return it keep the result pointer in r31 and have no tail call (8001ED30, 80045D04).
- Every function that a C++ file calls needs a prototype inside an `extern "C" { }` block. The block must not be a one-line `extern "C"` when several prototypes follow.
- Local arrays of a class with an array member leave a dead guard of the constructor loop (8006A084).

## Structs by value

- `lwz lwz stw stw` copy: a new variable with a first value (`VEC3 d = self->velocity;`), a by-value argument, or assignment of a plain C struct. `lfs lfs lfs stfs stfs stfs`: assignment of a `VEC3` class (`d = self->velocity;`) (8002A058, 8005E520, 800417EC).
- A function that returns a struct takes the address of the result in r3 and `self` in r4. If the result is changed afterwards, an explicit `T *out` parameter fits better.
- By-value arguments are copied from the last to the first. The copy at the lowest address is the last argument (800568C4).
- The original vector functions take values: `f32 Vec3_Length(VEC3 v)`, `f32 Vec3_Dot(VEC3 a, VEC3 b)`, `VEC3 Vec3_Normalize(VEC3 v)`. A prototype with pointers comes close but leaves an `fmr` in another place (800282FC).
- A by-value parameter is not mixed up with `*self`: a value written to it is used again after stores to `self` (80027394).
- Put the result of a by-value call in a local before `&&` or before it is used as a factor (80040F70, 8002BF34).
- An 8-byte struct of two floats is returned in r3 and r4. A 4-byte colour is passed as an address; a plain colour struct is copied byte by byte, one made from a `u32` as a word (8001D2E4, 800175FC).
- `self->scale = *(VEC3 *)&(const Vec3f &)GetScale();` with an inline getter by value gives the stack copy of the global HUD scale (8008CD8C, 8008522C).

## Vector and matrix code

The `psq_l`, `ps_add` and `ps_muls0` instructions come from the vector library (NW4R math), built into the function. Write `+`, `-`, `*` and `+=` with `include/wb/nw4r_vec3.h`.

- **Try `-ipa file` with the plain header first.** It is the likely setting of the game code. With it the left operand of an operator is worked out first, without it the right one. `WB_VEC3_REVERSED` turns the order round and imitates the setting. A few files match only without `-ipa file` (800FD7AC, 800FE304).
- `VEC3 v = a + b;` writes into `v`. `self->v = a + b;` goes through the stack.
- `vec / s` divides 1 by `s` once and multiplies with `ps_muls0`. If the reciprocal sits in another register, write `f32 inv = 1.0f / s; v *= inv;` (800E217C) or use the header form that writes the quotient back into the parameter (8006B28C, 800640A0).
- A named local for a scale factor: `f32 distance = a - b; pos -= forward * distance;` (80027394, 8002E400).
- `VEC3 dir = Vec3_Normalize(v); force = dir * self->f;` loads the field after the call; in one expression it is loaded before (800654AC).
- `ps_mr` instead of a second `psq_l`: only a matter of the order of instructions. Correct the float expressions and the place in the file, not the header (8001F0F4, 8001EFF4).
- Curves: write the weights inside the sum, `p[0] * (..) + p[1] * (..) + p[2] * (..) + p[3] * (..)`, with only `t2` and `t3` as locals, `t3` first (8001EFF4).
- Matrix copy with one float register: two nested loops, row < 3 and column < 4 (800240C4). Four loads and four stores: a loop over the rows with four locals (8002398C). A copy through integer registers: assignment of the whole matrix.
- Library operators are free functions, not members, when the order of the factors asks for it (8002E9BC).
- `VEC3(x, y, z)` loads its arguments in reverse; `v.x = ..; v.y = ..; v.z = ..;` loads x, y, z (8001DE28).
- `a.y = 0.0f` directly after `a = b * t + c` removes the dead store of y (800337BC).
- Vectors copied with `lwz/stw` in the library have a base struct with plain data (`struct Vec2 : Vec2Data`).

## Strings and data pools

- **Strings share one base register** (`lis; addi r31`, then `addi r4, r31, N`): `#pragma pool_strings on` with plain string literals (8003F540, 800704D0). With `#pragma readonly_strings on` they go to `.rodata`.
- The pool starts with the first text of the file. If all offsets are wrong by the same number, texts or tables of earlier functions are missing in front.
- **Tables share one base register**: define the tables of the original file as `static` arrays with their real contents, in the original order (800A5AA0, 80089B90, 801093B8, 8010B520). Unused `static` data stays in `.data`; unused `static const` data is dropped, unused `extern const` data stays.
- Where the earlier tables belong to other functions, a block of the right size can stand in for them: `const u8 sEarlierConstants[N]` (800E5040, 800FAE4C). It is not needed when the whole file is compiled together.
- A single string from a pool can be written `extern const char lbl_X[]; ... lbl_X + 0x10` (8010E728, 800E85EC).
- `static const char sX[] = "..."` keeps a text out of the string pool (800D8ED0, 800DC8E8).
- Names that follow each other at 4-byte steps are one struct of `char` arrays; separate arrays are aligned to 8 (8010B520).
- A table that is all zeros goes to `.bss` and gets another base. Static data written `= {0}` keeps the order of its definitions, without a value the order of first use (8008AA98, 80130600).
- `extern T name[]` (no size, or more than 8 bytes) is reached with `lis; addi`; small sized data through r13 or r2. A float in `.rodata` belongs to an array of more than 8 bytes (80027974).
- Function-local `static const char s[]` places a text behind an earlier local table.

## Recurring functions of the game

- **Task functions.** `*_Main`: `void *pads = g_padManager;` at the top, the main pad read inside the running step (800C095C, 800B9F94). `*_ExecChild`: call the child's slot 0x2C, delete it when it is dead (800F7C18). `*_WaitLoad`: the "all files loaded" test is an inlined helper (800DE1B8).
- **Input functions of menus**: `s32 pad = gGameData->mainPad; void *pads = g_padManager; s32 isOpen = 1; s32 moved = 0;` in this order (800C0610, 800B9BA8).
- **Load functions of views** (`*View_Load`) all have one source shape: 800B7164 and 8011C17C are good examples. Inline helpers for the model nodes, tables as static data, `static inline` creation of models, the scale at the end.
- **HUD loaders** in C++ with local constant tables on top and loop variables in the loops: 8007EB48, 8008CD8C, 8008522C.
- **Model nodes** (`ResNode`): small inline functions `ref`, `GetChild`, `GetNext`, `GetName`, `GetTranslate`, each with the library's check and `Panic` call. `child` is declared first and at function level (8004F1DC, 800D5128, 8008AA98).
- **Text output**: the inline functions of the library's text writer in 800175FC can be used unchanged in 8007621C and 80079F74.
- **Button states**: `anim = &anims[item * 6 + n]` stands before the store of the state in cases 1 and 2 and after it in case 0 (8011C970, 801239A4). All states: `for (...) state[i] = 1; cursor = 0; state[cursor] = 0;`.
- **Place of a model**: `SetTrans`, the scale vector and `Scale` are one inlined helper, which puts the scale vector lowest on the stack (80118644, 801093B8).
- **Random numbers** are the Mersenne twister in the form of mt19937ar-cok with a call counter (80021D9C, 800220B4).
- Fade alpha: `s32 alpha = (f32)floor(0.5f + 255.0f * x);`. Colour: `((b << 8) | a) | ((r << 24) | (g << 16))`.

## Order inside the file

- The compiler treats the **first function of a file that is not empty** differently from all later ones. A function that is alone in its file may match only behind another function (8001EFF4, 8001F0F4). Empty and unused static functions do not count.
- Some functions match only behind their real neighbours: 80024B98, 8002A418, 80039568. See [The neighbours in the file count](MATCHING.md#the-neighbours-in-the-file-count).
- The first function of a file that uses both `.data` and `.rodata` decides which base gets the higher register (801C7AD8).
- `stmw`/`lmw` or `_savegpr_NN` in the game's own code follows the use of floats: functions without float registers use `stmw`, nearly all with float registers call `_savegpr_NN`. A dead float in the source switches it too (80015B24).
- `lwz r4; b next; blr` without a frame is a small function of its own that ends in a jump (800D0E28). A last `blr` behind a `bctr` belongs to the function before it.

## File settings

A setting belongs to a whole original file. Write it on the first line: `/* wb-flags: ... */` and `/* wb-cc: ... */` (see [MATCHING.md](MATCHING.md)).

| Code | Compiler | Settings |
|---|---|---|
| Game | GC/3.0a5.2 | `-ipa file` is very likely, with `use_lmw_stmw off` where floats are used |
| Curve maths (8001EF90 to 80021A34), racer movement | GC/3.0a5.2 | `-ipa file`, plain vector header |
| Particle and sound driver (Bpc, Sdy) | GC/3.0a5.2 | the project's normal settings |
| NW4R (snd, ut, g3d, db) | GC/3.0a5.2 | `-ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off` |
| Home Button menu and its layout library | GC/3.0a5.2 | as NW4R, plus `-sdata 0 -sdata2 0` |
| OS, DVD, VI | GC/3.0a5.2 | `-ipa file -inline auto,level=8 -fp_contract off -use_lmw_stmw off -Cpp_exceptions off` |
| EXIBios.c | GC/3.0a5.2 | `-O3 -opt noschedule -use_lmw_stmw off -ipa file -inline auto,level=3` |
| KPAD.c | GC/3.0a5.2 | `-ipa file -fp_contract off -inline auto` |
| WPAD.c | GC/3.0a5.2 | normal |
| Wireless (mp, wd) | GC/3.0a5.2 | normal, with `use_lmw_stmw off` |
| Bluetooth | GC/3.0a5 | `-ipa file -use_lmw_stmw off -Cpp_exceptions off` |
| C++ exception runtime | GC/3.0a5 | `-inline auto,level=8 -fp_contract off`, not `-ipa file` |
| C library maths (acos, atan2, pow, sin ...) | GC/3.0a5 | `-fp_contract off -str reuse,pool,readonly` |
| printf.c | GC/3.0a5.2 | `-ipa file -inline auto -fp_contract off -str reuse,pool,readonly` |
| Debugger (MetroTRK) | GC/2.7 | `-Cpp_exceptions off -O4,p -inline deferred,auto -fp_contract on -str reuse,readonly -sdata 0 -sdata2 0` |
| DebuggerDriver.c | GC/3.0a5 or 3.0a3 | normal; 3.0a5.2 does not fit |

- GC/3.0a5 numbers constants that are moved out of a loop differently from 3.0a5.2. If all saved registers are shifted by one and a zero sits at the other end, try `/* wb-cc: GC/3.0a5 */`.
- The system library is the version that `libs/petari` calls `VERSION == RMGK01`; its line numbers in `OSPanic` calls fit.
- NW4R functions have no exception tables, so exceptions are off there.
- `-inline deferred` creates the functions of a file from last to first.

## Library code

- **`volatile`** is right only for hardware registers, for variables that NW4R itself declares `volatile` (`mPreparedFlag`, sequence variables, `mCurrentTask`, `mFinishFlag` ...), and for data that two threads of the sound driver share (`SdyCmd`, `SdyReq` and their flags). These are read again each time.
- **Interrupt lock**: `InterruptState lock = LockInterrupts();` with a small struct returned by value and an explicit unlock gives the saved state its register (801F755C, 80213EB8). Other functions need a lock class with a constructor and a destructor (80209C3C, 8020F0E8). The same holds for mutexes (80208E78).
- **Aligned members.** A function that touches a member or object with its own `__attribute__((aligned(32)))` is not simplified by the compiler: `cond ? 1 : 0` stays a branch, `bne; b` pairs remain, scaled indexes stay. Do not look for another optimisation level (801F2910, 8020E228, 8020E4E8). In such functions the declaration order decides nearly all registers, a later local gets the lower one.
- **Wireless work pointer.** `MP_Work` is a constant that is written at start and end. Read as a constant it is loaded once; through a cast that drops `const` it is loaded again after calls. `NULL` is `((void *)0)` there.
- `1 << aid` written at each use gets a high register, a local a lower one (801F35C0).
- `new (buffer) T(...)`: `if (p != NULL) p = ctor(p, ...); return p;` in an inline helper gives `mr; beq` before the call (80209C3C, 801D86E0).
- `if (IsEmpty()) return NULL; return &front;` and the `?:` form number the registers of later inlined copies differently (80209C3C).
- Conversion to a second base class: `if (object != NULL) object = AddOffsetToPtr(object, offset)`.
- The list iterator of NW4R by value, `for (it = list.GetBeginIter(); it != list.GetEndIter(); it++)`, gives the node the highest saved register (801E41D8).
- Pointer checks of the library (six `li rX, 1` and `clrrwi` tests) are an inline function `return a || b || ...;` with a `Panic` call, not a macro (80079F74).
- Offsets inside resource files: `ofs != 0 ? base + ofs : NULL` with a result variable and `if`/`else` (8006F0EC). These chains need `inline_depth(12)`.
- Names of library functions use `unsigned long`, so parameters of that type must be `unsigned long`, not `unsigned int`. For C files of the system library `#define s32 long` changes `slwi; add` into `mulli`.
- An unnamed namespace, not `static`, is right for the private helpers and objects of NW4R files.
- Data read from the particle files is byte-swapped by one inline function. The different instruction groups come only from its place in the code (801B7C40, 801BC004).
- `if (data == NULL) return data;` gives no `li r3, 0`, `return NULL;` does.
- Unreachable `b; blr` before a switch: `if (!flag) { ... } else { return; }` in front of an inlined function (80201810).
- `__sinit_` functions with long unrolled loops come from a static object with an array member (801E45F8).
- The exception runtime reads one stack member twice under two types (8014F20C).
- `(u32)(c & mask) == value` gives `cmplwi`, without the cast `cmpwi`.
- `twui` is unknown to the compiler's assembler; write `twi 31, r0, imm`.

## Still open

The build uses the original machine code for these functions. Drafts in C that behave the same are in `src_hand/unfinished`. "Words" counts the instructions that are already in the right place. `python tools/wb/report.py` shows the current totals.

Game:

| Address | Function | State |
|---|---|---|
| 8001415C | MemTree_InsertFixup | 616 instead of 628 bytes. The original reads `parent->parent` and `parent->left` twice, the compiler joins the reads. It matches only with that optimisation switched off or with a second type for the same links, and 80014428 speaks against the second type. |
| 80018F78 | FileManager_StartNext | 240 of 241 words. The file size behind `ARCGetLength` must be in r28, it is in r27. Loop shapes, return forms, helpers and all declaration levels do not change it. |
| 8001BC00 | Pad_HasFeature | The code matches, the function is not yet in its place in the file. |
| 80023C00 | EffectManager_Init | 104 of 106 words. One `li r4, 0x20` stands one place too early. About 20 ways to write the sum of the buffer sizes give the same. |
| 80035760 | RacerDuel_ExecuteEffect | 2013 of 2015 words. In case 29 `li r23, 0` must stand before `extsh r19, r0`. |
| 8009D384 | TextData_Parse | 103 of 105 words. One store stands one place too early, before a `mulli`. |
| 800A1508 | StoryScript_OpShowBg | 56 of 62 words. The command (r30) and the counter (r29) are swapped. |
| 800A1600 | StoryScript_OpShowBgSolid | 71 of 77 words. The same swap. |
| 800A9E50 | MenuDialogOk_Load | 280 of 394 words, right size. Four moving pointers must be in r16 to r19 and are in r28 to r31. |
| 80124718 | CRaceCameraBack_UpdateFollow | 250 of 314 words, right size. The two spring formulas `v = d * S - v * D` copy their constants with `fmr` in another way. |

For 8009D384, 800A1508 and 800A1600 there is a version that matches by reading the parameter through a pointer of another type. It is not used, because it does nothing except change registers.

Libraries:

| Address | Function | State |
|---|---|---|
| 801B8704 | Bpc_LoadKeys | 298 of 304 words. r4 and r5 are swapped between the two halves of the wrap mode. |
| 801C34A4 | BpcTexture_Release | 25 of 31 words. The original has an unreachable `b; blr` behind the test of the reference count. |
| 801D9064 | nw4hbm::lyt::Window::DrawFrame | 365 of 375 words. r9 and r10 are swapped in the first of the four corners. |
| 801E2864 | __HBMSEQRunEvent | 172 of 185 words, right size. |
| 801E2B48 | __HBMSEQInitTracks | 58 of 71 words, right size. |
| 801E6244 | Sdy_SetEffectPreset | 1038 of 1042 words. The memory size of the reverb is in r21 instead of r30. |
| 801E9174 | Sdy_UpdateListenerVelocity | 71 of 82 words. Order of two loads and the float registers. |
| 801EDDFC | Sdy_LimitVoicesA | 79 of 82 words. The address of a table is finished after two `li` instead of before them. |
| 801F21B8 | MPiReceiveFrame | The original keeps a normal call and a compare whose result is not used; every natural form becomes a jump. It matches if the buffer has a type with an aligned member, which nothing proves. |
| 801FF8CC | nw4r::snd::FxReverbHi::SetParam | 150 of 179 words, right size. |
| 80202234 | nw4r::snd::detail::SeqFileReader::ReadOffsetByLabel | 39 of 46 words, right size. |

The totals also count three entries that are not functions: 800044C0 is the interrupt vector table of the debugger, 80164E18 and 801653BC are padding.
