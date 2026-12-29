# The compiler

It is Hitachi's SHC, not the GCC that Bulk Slash was built with. Signs: no frame pointer, constants shared by several
routines, registers saved between other instructions, temporaries from `r3` down, and `switch` as `cmp/hs` / `mova` /
`mov.w @(r0,r1),r0` / `braf r0` with the table at the end of the routine.

The disc is dated 2 March 1995, so the version is 1.x to 2.x. **None before 5.0 (1996) was found.** Looked at: decomp.me's
archive, archive.org, and Sega's developer discs of May, June and November 1994, March, June and November 1995 and March
and June 1996 (the last incomplete). They have SHC's manuals, listings and libraries (Ver. 1.0, 1.02), but not the compiler.

Also looked at and not it: Cygnus GCC 2.7-96q3 for the Saturn (a GNU compiler; its `.A` libraries are GCC's too), and an SHC
5.0 Release 31 of November 1998, file for file the one measured below.

SHC's manual for Ver. 2.0 (ADE-702-095, file of January 1995, linked from SaturnSDK's documentation repository) has only `optimize = 0 | 1`:
no `cpu`, `speed`, `nospeed` or `macsave`. Sega's makefiles use `-cpu=sh2`, `-speed` and `-nospeed`, so the SHC they were written for is newer than that.

SSSDK 12.2 is GCC 12.2 and nothing else.

**A lead: the first release of Duck's TrueMotion S Developer Disk for the Saturn, from about January 1995.** Release 1c (April 1995) has no
compiler, but its notes say that release 1b (1 March 1995) removed the folders `\GCC` and `\HITACHI`, and its older text still lists
"HITACHI - Hitachi Toolset for Hitachi SH2". Not found on archive.org or Hidden Palace, which has a page for a disc of 8 December 1995.
What 1c does have:
- Sega's libraries of August to November 1994, stamped by SHC. All 106 modules are those of the June 1995 disc, so no new test.
- `SMP_PAD.OBJ`, by SHC of 31 January 1995, and a source a little newer than it: good for habits, not for a score. Two `and #15,r0` in
  a row stay in it (`set_imask(get_imask())`), ours merges them.
- how an outside developer called SHC then: `shc /op=1 /cpu=7600`, with no `speed` or `nospeed`.

**A better test than the game alone:** the libraries on the June 1995 disc are SHC's own output, and their source is beside them.
`SEGA_GFS.LIB` (header date 14 November 1994) has 18126 of its 37635 bytes in the game, in runs of 16 or more; `SEGA_GFS.LIB` of
February 1996 has 2323 of 39171. So the 1995 one comes from the game's compiler or a near relative. Where the game's GFS is of
another version than the source, the library can still agree with it. `SEGA_CDC.LIB` and `SEGA_DMA.LIB` are alike in this.
`tools/sysrof.py` reads these files (Hitachi's SYSROF format).

## What was never C
`tools/handmade.py` finds routines written in assembly, by instructions and operands that SHC doesn't write from C (the idea is from
`reshaped/shckit`). On Sega's libraries of 1995, where the source tells: no sign in 590 routines from C, and one in 17 of 33 from
assembly. So a sign can be trusted, and its absence says nothing. In the game 40 routines have one, 34 of them in `1ST_READ.PRG`: most of
all `06024D10` to `06024F45`, fixed-point arithmetic. They stay assembly.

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
none of it is here). With our settings off its output is Release 26's: all 63 of that project's parity cases are the same, and
all 62 with the project's own rules on.

`reshaped/kodachi` has eleven releases, 5.0 Release 10 to 5.1 Release 13, all stages in C, and runs on Linux without `wibo`. No rights are
given to its SHC source either, so it is used the same way. Its Release 26 writes the same text as Hitachi's for all 78 files of SBL
that `shcfit.py` compiles. Release 10, the oldest there is, isn't nearer: 0.468 and 41 routines, Release 26 0.473 and 43 (no settings,
no exact addresses). Of the 117 routines they compile differently Release 10 is nearer in 35, Release 26 in 56. It lacks the settings used here.
`SHC_DIR` can be its `build/r26`.

`tools/shcfit.py` compiles every file of SBL's source that has a module in the libraries of the June 1995 disc, 509 routines, with
the options of Sega's makefiles (`-speed`, `-nospeed`, or neither: `-nospeed` then), and compares each with Sega's. Likeness is
weighted by length. "Same code": the bytes can still differ, where a literal is as far away as the routines after it are long.

| Settings | Likeness | Same code | Same bytes |
|---|---|---|---|
| `ASM_READY_WAVES`, `SWITCH_ARCADE_BRANCH`, `GEN_TST_R0`, `GEN_OLD_RANK` | 0.470 | 45 | 30 |
| and `ASM_OLD_ISSUE=119` | 0.495 | 62 | 31 |
| the choice of registers, older jumps, each routine compared at its exact address | 0.593 | 160 | 38 |
| constants at the entry, one peephole pass less, conversions kept, signed masks | 0.631 | 167 | 39 |
| and seven of the arcade's rules | 0.641 | 170 | 41 |
| and `stc`/`ldc` blocks as they are, copies out of r0 | 0.646 | 181 | 41 |
| and masks in registers, slots not filled from behind the `if`, constants before r0 | 0.653 | 186 | 44 |
| the same with likeness measured as the longest common subsequence (see below) | 0.672 | 186 | 44 |
| + extensions kept, values read and stored through r0, bit fields by the library, their constants in registers, `a - b` left first (all of `FIT` in `shcfit.py`) | 0.746 | 206 | 49 |

Part of the third step is better measuring, not a better compiler: literals are now recognised over a whole module.

**5.0 can't match the game with its own settings alone.** But the difference is made of rules that repeat, so the rebuilt compiler is
being changed into the older one, a rule at a time. Rules of our own are in `shcbuild.py` and off unless asked for.

Done:
- **The scheduler** (`ASM_READY_WAVES=1`, `ASM_OLD_ISSUE=247`). `shcfit.py order` takes the blocks that have the same instructions as
  Sega's: 1274 of 1367 are in the same order. Those looked at come to the scheduler in another order. The rules:
  - at an address divisible by 4 anything may come, at the others no access to memory; so a routine must be compared where the
    library has it, modulo 4. 5.0 wants an access to memory at the first
  - what an instruction sets free waits for the next round
  - a loaded register is not waited for
  - a load from the literal pool is an access to memory and stays behind a store. 5.0 has an exception for it
  - the comparison before `bt` or `bf` stays last
  - a block that runs into a label, or ends in `jmp`, is left as it is
  - so is a block with `stc` or `ldc` in it, as `set_imask` makes (10 more routines, none worse)
- **The choice of registers** (`GEN_TST_R0`, `GEN_OLD_RANK=9`, `GEN_OLD_LEFT=95`, `GEN_OLD_PICK=31`): a tested value goes to r0; a scratch
  register that holds a known value is as good as an empty one; the left side of `a > b`, `a + b` and `a - b` gets its register first; `*p` of
  a pointer variable is loaded into the register that held the address; the address of a call goes to r3 each time.
- **Jumps** (`XJUMP_OFF`, `PEP_OLD_JUMP=37`): a jump to a jump stays, and so does `bt L / bra D / nop / L:`. No tails are merged.
- **Bytes and words at `@(d,rN)`** can be loaded to r0 only. They are copied to another register at once, 5.0 goes on in r0
  (`GEN_OLD_R0=103`), and a value isn't made in r0 because it will be stored there: `or r3,r2 / extu.w r2,r2 / mov r2,r0 / mov.w r0,@(2,r14)`.
- **Extensions** (`GEN_OLD_EXT=7`): chars and shorts are extended before they are compared or tested, and so is an int put into one, before
  it is stored. 5.0 leaves out all of these. One is dropped after all: that of r0 when r0 gets a constant next (`PEP_OLD_EXT=64`).
- **Bit fields** (`GEN_OLD_BITS=1`): one in 32 bits is written by calling `_bfslu`, never by `or #4,r0`. Sega's libraries do that 239
  times. A constant put into one counts as a use and is kept in a register (`MDL_OLD_IMM=4`): `mov #1,r13 / ... / mov r13,r0`.
- **The slot of `rts`** is filled over `add #4,r15` too (`PEP_OLD_LEAVE=1`). To 5.0 freeing the frame touches all memory.
- **Constants kept in a register** (`MDL_OLD_ENTRY=34`) are loaded at the routine's entry, unless all uses are in one block, or the
  routine's first block has them. 5.0 looks for the best place, such as the front of a loop.
- **Conversions** (`MDL_OLD_CAST=64`): an operation on chars and shorts is done in 32 bits with its `extu` and `exts`; 5.0 makes it
  narrower. `x op= y` is made narrower by both.
- `x &= ~0x26` with a 16-bit x is `mov #-39`, 5.0 loads H'0000FFD9 (`MDL_OLD_MASK=3`).
- **Masks** (`MDL_OLD_IMM=2`, with the 4 above 6): in `(x & 4) == 4` the 4 is used twice and gets a register (`mov #4,r7 / and r7,r3 / cmp/eq r7,r3`). 5.0
  takes the second one for an immediate that costs nothing (`and #4,r0 / cmp/eq #4,r0`). The game has 30 of the first kind and 3 of
  the second, as the atolm project (Panzer Dragoon Saga) counted before us. DMA: 0.733 to 0.881 with this rule alone.
- **Slots** (`PEP_OLD_SLOT=1`): nothing from behind the `if` is put into the slot of its `bt.s` or `bf.s`.
- `x &= c` and `x |= c` on a field out of reach load the constant first and then the r0 of `@(r0,rN)` (`PEP_OLD_CONST=3`): 27 of 28 in
  Sega's libraries.
- Two passes of the peephole stage didn't exist yet: the one that puts a copy into the operation after it, and the one that loads what
  is compared into r0 (`PEP_SKIP=12`; the second makes little difference, so it is less sure).
- `ASM_SPECREG=1` isn't a difference of the old compiler but the way around a bug in 5.0 Release 26, Hitachi's own program included: it
  can read the result of a multiplication (`sts macl,r0`) before the `mul.l`. The game never does.
- Of the arcade's rules: `MDL_LOOP_INV=3`, `GEN_MEM_INDEX=1`, `MDL_ARG_CONST=3`, `PEP_AUTOINC=1`, `GEN_R0VAR=1`, `MDL_TEST_REPLACE=1`, `MDL_MASK_AND=1`.
  Together they give 0.010; the last four little each, so they are less sure.

Still to do, each seen in several routines:
- `x |= 32` on a field out of reach: `mov.w @(r0,r14),r0 / or #32,r0 / mov #56,r1 / add r14,r1 / mov.w r0,@r1`; 5.0 takes r2 and r3
- a complicated argument is computed before the simple ones
- a slot is filled from fewer places still (`rts / nop`)
- a call to a routine far away in the same file is `mov.l X,r3 / jsr @r3`, 5.0 has `bsr`
- a loop computes `table[i]` afresh each time, 5.0 keeps a pointer that it steps
- which register comes next after an `else`: r2 in Sega's code where the part before it ends in a call, ours has r3. That calls don't
  count, or that the register kept for the jump doesn't, are both wrong (173 and 205 routines instead of 206)
- `&table[i]`: each part is scaled by itself (`shll2 r0`, `shll2 r3`, `shll r3`, `add`), 5.0 adds first and scales the sum
- `switch`: the comparisons stand behind the cases, 5.0 has them in front
- returns that share an exit jump to it, 5.0 copies the exit

**Likeness** is 2 x the longest common subsequence of instructions / the length of both. Until December 2026 it was `difflib`'s `ratio()`, which takes
the longest run first and can halve the score of a routine for one block that moved. It judged two of the rules above wrongly.

## The C runtime in the game

The game has some of the routines of Hitachi's own C library. The edition of 1993 (`SHCLIB.LIB`, tool C_SH 9308051, on Sega's developer CDs of May
and June 1994) has seven of them byte for byte: `_bfslu` (ROUND1, ROUND4), `_bfswu` (ROUND8), and in the main program `_modls`, `_modlu`,
`_quick_strcpy`, `_slow_strcmp`, `_slow_strcpy`. `_divls` and `_divlu` are other code, for the SH7604's divider. `abs`, `memcmp`, `memmove`, `memset`,
`strncmp`, `strncpy` and `_quick_strcmp` were compiled anew by a later compiler, so they are short samples of it from the game itself. The names
are in `decomp/symbols.txt`. Between 1993 and the game it learned to fill the slots of `bt.s` and `bf.s`.

## The search for the compiler itself

Not found by anyone so far. What is known, partly from atolm's `docs/FINDING_THE_COMPILER.md` and `docs/FINDINGS/shc_acquisition_hunt.md`:
- Ver. 2.0 is of March 1994, 4.1B of 1 February 1998, 5.0 of December 1998. Nothing dates the ones between. Any before 5.0 is worth having.
- There was a **Ver. 3.0B**, and Saturn developers used it: in Sega's developer FAQ (`ssddv25/segahtml/faq/prog/p07_10.htm` in
  luckyseoul/saturn-docs) somebody changed to it and their IP no longer booted. The FAQ's own line for the Saturn is
  `shc -CPU=7600 -def=_SH /i=segalib\include /optimize=1 /speed sample.c` (`faq/devl/p04_10.htm`).
- That FAQ entry also dates a change: from 3.0B on a global that a loop waits for is kept in a register unless it is `volatile`.
- The Ver. 4 manual (1997, bitsavers and archive.org) has options that the one of 2.0 hasn't. Sega's build files of 1994 use some of them already
  (`/CP=76`, `/SP`, `/NOSP`), so the compiler is newer than the 2.0 manual. Its listings are too short to tell 4 from 5.0: ours makes the same code
  from its example `multipli`, but for the multiplication, which it does for an SH1.
- luckyseoul/saturn-docs (Sega's discs and FAQ) has no Hitachi compiler either. Its `files/compiler.rar` has the 2.0 manual.
- atolm counted 417 function starts of Hitachi's kind in Panzer Dragoon 1 and 14 of the other, and found none of Sega's compiled modules
  in it. It has documented faults of 4.1B to 5.1C only.
- Hitachi's headers say nothing about the version: `stdio.h` has "SH SERIES C Compiler Ver. 1.0, Copyright (c) 1992" in the Dreamcast's
  SDK too, so 5.x still came with it. Look at what the compiler itself or a listing says.
- It came on floppy disks, DAT or cassette until July 1998. An object it makes is SYSROF; one that makes ELF is too new.
- A disc of Hitachi's own workshop (HEW) is no use, the first came with 5.1.
- The oldest in archive.org's `NaomiSDK` is 5.0 Release 10. Hitachi's old download pages have 5.1 only.
- Sega's developer discs have Hitachi's libraries, manuals and objects, not the compiler. The one hint against that: the TrueMotion 1c
  disk's notes speak of a `\HITACHI` folder with tools in the release before it.
- `SHERRY.EXE` (32X kit, May and June 1994) is called a C compiler on retroreversing.com. It is an SH assembler and simulator of 1993.
- The 32X kit's `HITACHI/TUTORIAL/SH7030/HITACHI/TEST.LST` (8 February 1994) is a listing by "SH SERIES C Compiler (Ver. 1.0)", made on a
  PC in `C:\SHC` by someone who wrote it for Hitachi (HMSI). Small and with an earlier compiler than the libraries', but its output.
