# Matching C

The game was built with Hitachi's SHC of about 1994, which nobody has found. We use a later one changed to behave like it. That work has a repository of
its own, **[saturn-shc](https://github.com/wootbeer/saturn-shc)**: how to set it up, what the old compiler did differently, and where it was looked for.
`tools/match.py` needs a clone of it beside this folder (or `SATURN_SHC` set to where it is).

## The game's own C

`src/PROGRAM/*.c`, compared by `tools/match.py`: every routine is compiled at the game's address and compared instruction by instruction, with
constants and addresses. `python tools/match.py src/main/collide.c set_line` shows a routine side by side with the game's.

378 routines of `main` so far: **290 have the game's code**, 125 of them also the constants in the same places. The other places depend on the
routines around them, so they can only be checked once whole files are written.

| File | What | Same code |
|---|---|---|
| `collide.c` | bodies, layers and cells, what hits what | 23 of 28 |
| `matrix.c` | matrices and their stack | 45 of 50 |
| `screen.c` | the display's registers, transfers in the blanking time | 15 of 19 |
| `sound.c` | the sound driver's side, starting the second processor, what can be aimed at | 14 of 22 |
| `step.c` | counters, by kind | 9 of 9 |
| `copy.c` | copying, copies put off | 8 of 8 |
| `task.c` | the list of tasks | 6 of 8 |
| `ring.c` | pairs waiting in a ring | 3 of 3 |
| `trig.c` | arctangent, arcsine, square root, directions to angles | 3 of 9 |
| `angle.c` | the nearest of four directions | 2 of 4 |
| `codes.c` | the hidden codes | 12 of 17 |
| `view.c` | the scroll planes: place, size, loading, turning | 19 of 22 |
| `memory.c` | memory by the piece | 5 of 5 |
| `main.c` | parts of the start, the film stream | 6 of 6 |
| `draw.c` | drawing shapes on either processor, the light | 29 of 33 |
| `sort.c` | what is drawn, sorted by depth | 4 of 5 |
| `sprite.c` | sprites, moving pictures, what is on the screen | 15 of 17 |
| `line.c` | lines, plain, clear and shaded | 6 of 9 |
| `input.c` | the controllers: what the buttons mean, repeats, taps, long presses | 10 of 11 |
| `text.c` | text on a scroll plane | 8 of 10 |
| `files.c` | reading files, and the queue of them | 3 of 4 |
| `state.c` | what something does, and what it does next | 6 of 6 |
| `puff.c` | small tasks: moving pictures that go by themselves | 8 of 17 |
| `round.c` | odds and ends of a round | 11 of 18 |
| `area.c` | the area of a flat shape | 0 of 2 |
| `rider.c` | drawing the dragon and its rider, in each way of moving | 8 of 16 |
| `burst.c` | what bursts | 3 of 7 |
| `picture.c` | pictures on the screen | 2 of 4 |
| `start.c` | the start of a program | 1 of 3 |
| `unpack.c` | unpacking | 3 of 3 |
| `machine.c` | the processor's own registers | 3 of 3 |

Nearly all of the others have the right instructions and differ in the register or the place of a few; `python tools/match.py FILE` lists them.

How the C of the game was written, and what it showed about its compiler: `docs/RULES.md` there. The settings are the profile `panzer`.

## What was never C
`tools/handmade.py` finds routines written in assembly, by instructions and operands that SHC doesn't write from C (the idea is from
`reshaped/shckit`). On Sega's libraries of 1995, where the source tells: no sign in 590 routines from C, and one in 17 of 33 from
assembly. So a sign can be trusted, and its absence says nothing. In the game 40 routines have one, 34 of them in `1ST_READ.PRG`: most of
all `06024D10` to `06024F45`, fixed-point arithmetic. They stay assembly.

## The C runtime in the game

The game has some of the routines of Hitachi's own C library. The edition of 1993 (`SHCLIB.LIB`, tool C_SH 9308051, on Sega's developer CDs of May
and June 1994) has seven of them byte for byte: `_bfslu` (ROUND1, ROUND4), `_bfswu` (ROUND8), and in the main program `_modls`, `_modlu`,
`_quick_strcpy`, `_slow_strcmp`, `_slow_strcpy`. `_divls` and `_divlu` are other code, for the SH7604's divider. `abs`, `memcmp`, `memmove`, `memset`,
`strncmp`, `strncpy` and `_quick_strcmp` were compiled anew by a later compiler, so they are short samples of it from the game itself. The names
are in `decomp/symbols.txt`. Between 1993 and the game it learned to fill the slots of `bt.s` and `bf.s`.
