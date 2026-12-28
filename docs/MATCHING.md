# The compiler

It is Hitachi's SHC, not the GCC that Bulk Slash was built with. Signs: no frame pointer, constants shared by several
routines, registers saved between other instructions, temporaries from `r3` down, and `switch` as `cmp/hs` / `mova` /
`mov.w @(r0,r1),r0` / `braf r0` with the table at the end of the routine.

The disc is dated 2 March 1995, so the version is 1.x to 2.x. **None before 5.0 (1996) was found.** Looked at: decomp.me's
archive, archive.org, and Sega's developer discs of May, June and November 1994, March, June and November 1995 and March
and June 1996 (the last incomplete). They have SHC's manuals, listings and libraries (Ver. 1.0, 1.02), but not the compiler.

Also looked at and not it: Cygnus GCC 2.7-96q3 for the Saturn (a GNU compiler; its `.A` libraries are GCC's too), and an SHC
5.0 Release 31 of November 1998, file for file the one measured below.

**A better test than the game alone:** the libraries on the June 1995 disc are SHC's own output, and their source is beside them.
`SEGA_GFS.LIB` (header date 14 November 1994) has 18126 of its 37635 bytes in the game, in runs of 16 or more; `SEGA_GFS.LIB` of
February 1996 has 2323 of 39171. So the 1995 one comes from the game's compiler or a near relative. Where the game's GFS is of
another version than the source, the library can still agree with it. `SEGA_CDC.LIB` and `SEGA_DMA.LIB` are alike in this. To
do: read these files (Hitachi's SYSROF format) in `tools/shcscore.py`.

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

## The rebuilt compiler
`gibletto/shc-5r26-decomp-sf3` has four stages of 5.0 Release 26 in C, with settings for what an arcade game's own compiler
did differently. `tools/shcbuild.py` builds them with MinGW, out of a clone that is only read (no licence was seen in it, so
none of it is here). With the settings off its output is Release 26's: 62 of that project's 63 parity cases are the same, and the
odd one is a hang of `wibo`, in another case each time and also with Hitachi's own programs.

`tools/shcscore.py` compiles GFS and compares the 162 routines that have a name here. Likeness is weighted by length; GFS_MMB, MMF,
SFB and SFF don't compile. These numbers can't be set against the table above, which is a mean over one file.

| Settings (`-nospeed`) | Likeness | The same |
|---|---|---|
| all off: Release 26 | 0.695 | 16 |
| `ASM_READY_WAVES` | 0.696 | 16 |
| and `SWITCH_ARCADE_BRANCH`, `GEN_TST_R0` | 0.715 | 17 |
| and `GEN_OLD_RANK` (ours, in `shcbuild.py`) | 0.719 | 17 |

**So 5.0 can't match the game, with any of its settings tried so far.** Not every setting was tried: a search of all of them was
stopped, because it compared routines at the wrong addresses.

But the difference is made of rules that repeat, so the rebuilt compiler could be changed into the older one, with GFS as the test.
Known so far:
- The scheduler wants a memory access at an address divisible by 4 and none at the others, so a routine must be compared where
  the game has it, modulo 4. `shcscore.py` does that.
- What an instruction sets free waits for the next round (`ASM_READY_WAVES`, found in the sound driver of Street Fighter III
  New Generation, by an SHC older than Release 26). It gives most of the order in `GFTR_Setup`.
- A tested value goes to r0 (`GEN_TST_R0`), and a scratch register that holds a known value is as good as an empty one (`GEN_OLD_RANK`).

Still to do, each seen in several routines:
- `a > b` and `a + b`: the game fills the register of the left side first, 5.0 the right one's
- `*p` of a pointer variable is loaded into the register that held its address (`mov.l @r3,r3`)
- prologue and epilogue: `add #-n,r15`, `sts.l pr` and `mov r14,r0` come before a literal's load, 5.0 has them after it
- `&table[i]`: each part is scaled by itself (`shll2 r0`, `shll2 r3`, `shll r3`, `add`), 5.0 adds first and scales the sum
- `if (a & b)` with two variables: `and`, `tst`; `GEN_AND_TEST` is meant for this
- `bt L / bra D / nop / L:` is also kept at `return`, `break` and the end of a loop
- `switch`: the comparisons stand behind the cases, 5.0 has them in front
- returns that share an exit jump to it, 5.0 copies the exit
