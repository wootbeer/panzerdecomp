# Building

Needs Python 3, GNU binutils for `sh-elf` (Debian, Ubuntu and WSL: `apt install binutils-sh-elf`) and your disc image in
`gamefiles/`. A `.chd` also needs `chdman`, which comes with MAME (`apt install mame-tools`).
```
python tools/build.py
```
This takes the files from your disc, makes `decomp/*.s` from them, builds each program and checks that it is the same as
the original. The assembly is the game's own code, so it isn't in the repo. If the tools aren't in `PATH`, set `SH_PREFIX` to
what comes before `as` (such as `C:/sh/bin/sh-elf-`), and `CHDMAN` to `chdman`.

What the assembly is made from:
- `decomp/symbols.txt`: names of routines and variables, by program
- `decomp/hardware.txt`: the Saturn's registers and the boot ROM's routines
- `decomp/entries.txt`: code that can't be found by following the program

## Tools
- `tools/disc.py`: takes the files out of the disc image, to `build/us/disc/`
- `tools/modules.py`: the programs, and where each is loaded
- `tools/sh2.py`: SH-2 instructions
- `tools/codemap.py`: finds the code; run it for how much of each program is code
- `tools/names.py`: names, and the same routine in several programs
- `tools/gen_asm.py`: makes the assembly, and counts the names
- `tools/match.py`: compares C with the game; needs [saturn-shc](https://github.com/wootbeer/saturn-shc), see `docs/MATCHING.md`
- `tools/handmade.py`: finds routines that were written in assembly
