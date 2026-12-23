# Checking names in the running game

The tools in `tools/wb/dolphin` run the game in Dolphin with a virtual Classic Controller. They use a **test copy** of the program in which every
game function counts its calls and can be switched off. The project's own `main.dol` is never changed. Every game has its own settings folder.

| File | What |
|---|---|
| `instrument.py OUT.dol` | makes the test copy (for `DATA/sys/main.dol` of an unpacked disc) |
| `session.py serve DIR DOL PORT [STATE]` | opens a game and waits for commands (run it in the background, about 5 s to start with a state) |
| `session.py PORT 'commands'` | sends commands, see the head of the file |
| `seen.py LIVEDIR START END [open/all/unrun]` | names, how sure they are, and on which screens they ran |
| `live.py` | the parts: controller, memory access, settings. Dolphin's own debug connection also works but slows the game to about 8 frames per second |

## Commands
`press('a')`, `press('down',n=3)`, `hold('b',2)`, `stick(-0.5,0,1.5)`, `keep('b')` / `free()`, `wait(2)`, `mark('NAME')`, `shot()` (gives the path of a picture:
look at it), `since(2,'Pattern')`, `fn('Name')`, `off('Name')`, `off('Name',1)`, `on()`, `u32(a)`, `s16(a)`, `f32(a)`, `read(a,n)`, `write(a,bytes)`, `save()`.
Functions and variables you define stay between commands. One command may take at most about 160 seconds.

- Menus: d-pad selects, `a` = OK, `b` = back. Race: `b` accelerates, stick steers, `a` uses the selected card, `r3` (+) pauses. The other buttons: find out.
- `mark` stores everything that ran since the last mark. Mark right before and right after the action you test, otherwise too much is mixed.
- `off` works at once and costs nothing: **the best test**. Compare a picture before, with the function off, and after `on()`.
  Functions that return a pointer crash the game when switched off. After a crash (`DOLPHIN HAS CLOSED`, or pictures that no longer change) start again from the state.
- Counters in a save state are those from the moment of saving. The first `mark` after a start therefore only sets the starting point.
- Locked things can be opened by writing to memory: see `gGameData`, the structures in `include/wb` and [STRUCTURES.md](STRUCTURES.md).

## How sure
- **confirmed**: something was seen that would have been different if the name were wrong (effect of `off`, values passed in, memory that changes as the name says).
- **consistent**: it ran only where the name lets one expect it, no more.
- **wrong**: what was seen contradicts the name.
- **not reached**: never ran.

## Result of 2026-12-22
All 1481 names that were only 'likely' or 'guess' were tested in the running game: 974 confirmed, 362 ran only where expected, 38 never ran, 107 got a new name.
The new names were checked twice, **the 974 confirmed ones once**. For constructors and destructors a test proves the role, not the wording of the class name.
`functions.csv` now says for game functions: 1814 proven, 1079 tested, 323 likely, 68 guess. 'tested' = confirmed in the running game. The evidence column says how.
What was learned about fields and numbers is in [GAME_FACTS.md](GAME_FACTS.md).
After renaming a structure field also change the drafts in `build/RYOEA4/m2c_typed`, otherwise functions drop out of the count.
