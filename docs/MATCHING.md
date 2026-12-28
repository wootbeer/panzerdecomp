# The compiler

It is Hitachi's SHC, not the GCC that Bulk Slash was built with. Signs: no frame pointer, constants shared by several
routines, registers saved between other instructions, temporaries from `r3` down, and `switch` as `cmp/hs` / `mova` /
`mov.w @(r0,r1),r0` / `braf r0` with the table at the end of the routine.

The disc is dated 2 March 1995, so the version is 1.x to 2.x. **None before 5.0 (1996) was found.** Looked at: decomp.me's
archive, archive.org, and Sega's developer discs of May, June and November 1994, March, June and November 1995 and March
and June 1996 (the last incomplete). They have SHC's manuals, listings and libraries (Ver. 1.0, 1.02), but not the compiler.

## How far 5.x is from it
SBL's source is on the June 1995 disc and its object code is in the game, so the two can be compared without guessing at C.
Sega's makefiles give the options: `/CP=76 /OP=1 /SP` (SH-2, optimised, for speed).

`GFS_TRN.C`, 41 routines, mean likeness to the game's instructions:

| | `-speed` | `-size` | `-nospeed` |
|---|---|---|---|
| 5.0 Release 10 | 0.746 | 0.795 | 0.772 |
| 5.0 Release 26 | 0.777 | 0.767 | 0.798 |
| 5.0 Release 31 | 0.774 | 0.768 | 0.798 |
| 5.1 Release 01 | 0.766 | 0.764 | 0.795 |

Only the smallest routines come out the same. The rest differ in ways the C can't change:
- the game keeps `bt L / bra D / nop / L:`, 5.x makes it `bf D`
- other instructions go between the register saves, in another order
- 5.x keeps values in registers that the game reads again (`mov r4,r14` and `r13 = 0`, against one register)
- a tested value goes to `r0` in the game, to `r2` or `r3` in 5.x

So a routine can't be proved right with 5.x. SBL's source is the test for any other compiler: the right one gives the GFS
part of `1ST_READ.PRG`, `0603333C` to about `06039340`, byte for byte: `tools/shctest.py`.
