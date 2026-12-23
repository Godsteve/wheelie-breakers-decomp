# Contributing

Help is welcome: finishing the last functions, better names, better notes, or a correction.

## Rules

- **No leaked or confidential material**, not even to look something up. Use the game's own machine code, or public sources whose licence allows it.
- **No game files.** Never add `main.dol`, disc images, pictures, sound, text or compilers. `.gitignore` keeps `orig/` and `build/` out.
- What you contribute is published under the [MIT licence](LICENSE).
- Credit every outside source in [CREDITS.md](CREDITS.md), with its licence.

## How to help

1. Set up the build as described in [README.md](README.md#build).
2. Read [docs/MATCHING.md](docs/MATCHING.md), and [docs/PATTERNS.md](docs/PATTERNS.md) for what the compiler does with different ways of writing the same thing.
3. Pick something:
   - an unfinished function from `src_hand/unfinished` (what is still different is listed at the end of `docs/PATTERNS.md`)
   - a field called `unkXX` whose meaning you have found out
   - a note that is unclear or wrong
4. Build. The last step compares `main.dol` with the original and must still succeed.
5. Open a pull request. Say what you changed and how you know it is right.

## Style

- Every function has a comment above it that says what it does, in plain words.
- Names say what a thing does. Functions are written `Class_DoSomething`, fields `likeThis`.
- An unknown stays `unkXX` with its offset. Write "probably" when you are not sure.
