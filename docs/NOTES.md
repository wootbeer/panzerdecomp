# How the game is put together

`1ST_READ.PRG` is loaded at `06004000` and stays. It loads one overlay at a time at `06090000`: the file as it is, code first,
from its first byte. Models and pictures (`.DAT`, `.SP0`, `.SP1`) and sound (`.SN0`, `.SN1`) are files of their own.

| Program | File | What |
|---|---|---|
| main | `1ST_READ.PRG` | the game's core and Sega's libraries |
| segalogo, title | `SEGALOGO.PRG`, `TITLE.PRG` | what the names say |
| demo1, demo5, demo8 | `DEMO1.PRG`... | by their names, the title's demos of rounds 1, 5 and 8 (to be checked) |
| round0 | `ROUND0.PRG` | Episode 0, the hidden shooting range |
| round1-5 | `ROUND1.PRG`... | Episodes 1 to 5 |
| round8 | `ROUND8.PRG` | Episode 6 |
| round10 | `ROUND10.PRG` | the Last Episode. There is no 6, 7 or 9 on the disc |

Each overlay has mostly code of its own: about 9 routines are the same in all, where Bulk Slash's stages share 400.

## Libraries
Linked in after the game's own code, from about `0601E000` (GFS from `0603333C`). It is SBL, not SGL: GFS (files), PCM and
CPK (films) were found by compiling SBL's source and laying it beside the game.

The files of each program are listed in `program_files`, and `load_program_files` loads them: `.DAT` to `00280000`, `.PRG` to
`06090000`, `.SN0` to the sound RAM at `05A26940`, `.SP0` to VDP1's at `05C28740` (uncached addresses).

## Speed
`frames_per_picture` starts at 3 and Wizard Mode makes it 2: if it is what it looks like, 20 and 30 pictures a second on a 60 Hz
console, with the game's own steps going with them (so half as fast again). For the port, to be checked in the main loop.
