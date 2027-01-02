# Matching C

The game was built with Hitachi's SHC of about 1994, which nobody has found. We use a later one changed to behave like it. That work has a repository of
its own, **[saturn-shc](https://github.com/wootbeer/saturn-shc)**: how to set it up, what the old compiler did differently, and where it was looked for.
`tools/match.py` needs a clone of it beside this folder (or `SATURN_SHC` set to where it is).

## The game's own C

`src/PROGRAM/*.c`, compared by `tools/match.py`: every routine is compiled at the game's address and compared instruction by instruction, with
constants, addresses and where each jump goes. `python tools/match.py src/main/collide.c set_line` shows a routine side by side with the game's.

597 routines of `main` so far: **435 have the game's code**, 323 of them also the constants in the same places. The other places depend on the
routines before them in the file, and so does the order of a few instructions, so they can only be right once a file has all its routines.

Many that aren't counted as the same are right between one jump and the next and differ only in where the constants landed, and by that in the order of a
few instructions. Their C is done: they come right by themselves when a rule of the compiler is found, as ten did at once in January 2027.

| File | What | Same code |
|---|---|---|
| `collide.c` | bodies, layers and cells, what hits what | 31 of 41 |
| `matrix.c` | points and directions through a matrix; matrices and their stack | 47 of 51 |
| `screen.c` | the display's registers, transfers in the blanking time | 18 of 20 |
| `sound.c` | the sound driver's side, the second processor, what can be aimed at | 16 of 29 |
| `copy.c` | copying, copies put off | 8 of 8 |
| `task.c` | the list of tasks | 6 of 8 |
| `trig.c` | arctangent, arcsine, square root, directions to angles | 5 of 8 |
| `codes.c` | the hidden codes | 13 of 15 |
| `view.c` | how the scroll planes are shown, where they stand and how large; planes in files; turning them | 29 of 41 |
| `memory.c` | memory by the piece | 5 of 5 |
| `main.c` | the main loop with the pause; parts of the start, the displays of the logos and the movie, the film stream | 9 of 16 |
| `draw.c` | drawing shapes on either processor, the light | 50 of 71 |
| `sort.c` | what is drawn, sorted by depth | 4 of 6 |
| `sprite.c` | sprites, moving pictures, what is on the screen; the corners of a flat thing, or of a band | 20 of 28 |
| `line.c` | lines, plain, clear and shaded | 9 of 9 |
| `input.c` | the controllers: what the buttons mean, repeats, taps, long presses | 10 of 16 |
| `text.c` | text on a scroll plane | 8 of 14 |
| `files.c` | reading files, the queue of them, and the disc's music | 5 of 7 |
| `puff.c` | small tasks: moving pictures that go by themselves | 6 of 9 |
| `dragon.c` | the dragon's own task: how it begins in each episode, and what it does each time | 3 of 5 |
| `round.c` | odds and ends of a round | 2 of 3 |
| `way.c` | the way through an episode, place after place | 1 of 3 |
| `area.c` | how large all that is drawn is, whole and on the screen: a shape cut off at the four sides, and its area | 0 of 4 |
| `rider.c` | what something does and what it does next; drawing the dragon and its rider, in each way of moving | 29 of 33 |
| `burst.c` | what bursts | 4 of 7 |
| `start.c` | the start of the game | 1 of 2 |
| `unpack.c` | unpacking | 3 of 3 |
| `machine.c` | the processor's own registers | 2 of 2 |
| `creature.c` | what flies along a path | 8 of 9 |
| `random.c` | random numbers | 0 of 1 |
| `empty.c` | routines that do nothing | 3 of 3 |
| `aim.c` | aiming | 1 of 1 |
| `shot.c` | the enemies' shots, and how they aim | 9 of 13 |
| `reel.c` | reels of pictures | 2 of 2 |
| `shape.c` | pictures that stand upright, as big as they are far, and lines of light | 5 of 11 |
| `fade.c` | windows for the sprites, the shifts of the colours | 1 of 4 |
| `script.c` | lists of orders that tasks follow | 0 of 2 |
| `flight.c` | the dragon's matrix, the eye and its ways | 5 of 14 |
| `settings.c` | the settings at the start, and the files that stay loaded | 1 of 1 |
| `title.c` | the movies before the title | 2 of 2 |
| `programs.c` | the files that a program needs | 1 of 1 |
| `begin.c` | VDP1 and the lists of what is drawn, at the start | 0 of 1 |
| `gauge.c` | the life that is left, the enemy's, and the radar | 5 of 7 |
| `ending.c` | the endings: the movies, and the pictures and names after them | 4 of 6 |
| `words.c` | the words over the movies, and before the game | 1 of 2 |
| `options.c` | the menus of the settings and the buttons, and lists of pictures | 6 of 8 |
| `steer.c` | the nearest of four directions; how the dragon leans and turns its nose as the pad is pushed; rolling | 6 of 9 |
| `passages.c` | from one part of the game to the next: the title, a round from start to end, what comes after | 7 of 14 |
| `frame.c` | what is done at the end and the start of each picture | 2 of 3 |
| `project.c` | a point through the matrix, and to the screen; clipping | 5 of 7 |
| `shown.c` | a thing in its place, turned | 3 of 3 |
| `sight.c` | how far the dragon may go from the way, its wings; the eye's place; the sight, and firing | 3 of 7 |

Nearly all of the others have the right instructions and differ in the register or the place of a few; `python tools/match.py FILE` lists them.

### Which routines were one file

A call within a file is `bsr` where it reaches, one to another file always `jsr`. So `jsr` to something near proves a boundary between the two, and
`bsr` that there is none: 725 near calls and 117 far ones, without a contradiction. That is how the sources here are grouped where it says
anything. Their names are ours.

Some routines are right and don't show it yet, because routines that belong between them and what they call aren't in C.
`second_06022AC4` came right that way. `draw_0602098C`, `in_sight_turned` and `step_060081E4` give the game's code when what they call is as far away as in the game. They count as not
matching until the file is whole.

The constant pools show it as well. The compiler puts one where the way back to the oldest constant gets long, and what it counts goes on from routine
to routine through a file. So if the first pool of a routine comes too early or too late in ours, routines before it are missing from the file, or
don't belong there. Sorting the sources that way gave 28 routines their bytes, and 2 their code, without a word of C changed (`steer.c`, `view.c`,
`sprite.c`, `sight.c`, `shown.c`). What isn't in C yet, or isn't right, still spoils the places after it.

### What a last difference often came from
- helpers that never existed: in the tests of what hits what and in the angles, every sum is written out, `fixed_mul(v[0], v[0]) + fixed_mul(v[2], v[2])` and not an inlined `square`. The argument of an inlined routine gets a place of its own, and that alone moves the registers
- a limit with a store in each branch: `(a = to[0]) > most ? (to[0] = most) : (to[0] = a);` keeps the value in a variable and gives the game's code where `to[0] = to[0] > most ? most : to[0]` does not (`stay_on_way` went from 0.74 to 0.93, `find_eye` from 0.78 to 0.92)
- `register`: `fall_down` went from 0.51 to 0.86 with it on its pointer and its difference. Tried on every other unfinished routine it helped in three and made most of the rest worse, so it is a word for single routines and not a habit of the source
- an array or one object: `f(table)` and `f(&object)` are the same address and not the same code; the address of an object is read again at each use or kept in another register. `step_06024FB2` is right with it, `step_06004778` and `episode_select` gained 4 of 100 each
- `while (*++f != 0)` and not `f++; } while (*f != 0)` (`run_06015C98`)
- the two copies of a register set to 0 through a short: `short n = 0; sets[1].x = n; sets[0].x = n;` (`show_names` from 0.89 to 0.99). In most places it is `sets[0].x = sets[1].x = 0`
- a rectangle or the like inside another struct is reached through a pointer set in the same expression: `(r = &way->side, (r->left + r->right) / 2)`
- no loop at all: a `bra` to the next instruction with a `nop` only goes around the constants that stand there
- `if (x) return; ... goto draw;` where a `break` would do: the jump goes straight to the end instead of to a second jump (`step_06028B1E`)
- a block in braces, as a macro makes it, instead of an inlined routine or variables of the whole routine; only one level is inlined
- `short at[4]` instead of two pairs: the order of stores to it
- `return x; else if (...)` instead of a second `if`: it decides between r2 and r3 for what is tested
- `if (++n >= 20)` in one, not two statements; `x = p->q - 1; p->q = x;` instead of `x = --p->q`
- one variable that holds a constant twice; the order of the declarations is the order of their constants
- the address of a local array passed as it is, or through a pointer variable of its own
- a local pointer set once at the top of a loop's body (`Drawn *to = d;`) or once in each case: the code is nearly the same, but r10 and r11
  change places. Both are found in `draw.c`
- `x = 0; changed = 1;` as two statements and `x = 0, changed = 1;` as one: the order of the loads around them (`step_title_picture` needs the
  first, the sea the second)
- `t->now++; if (t->now == ...)` and `if (++t->now == ...)`: the next scratch register; `if ((t->left = t->left - 1) <= 0)` keeps the store in
  front of the test where `--t->left <= 0` moves it behind the branch
- the two halves of a table as two arrays of a struct, `table->first, table->second`, and not `table, table + 512`: the address is kept on the
  stack for the second use (the sea went from .81 to .93 in the training course and from .82 to .90 in the second episode, with the next one)
- `if (x == 0) y = -11; else y = x;` with the store in both branches, and the angles read as an array of `short`
- a command for the drawing written out in the routine, and only what adds it to the list inlined (`step_06095342` .49 to all of it, `draw_bars` .59 to .97)
- `{ Place *from = p; f(from->at[0], from->at[1]); }` with `long at[2]` first in the struct: the address is kept on the stack and copied twice
- a counter alone at its address may be the first of an array: `count[0]` gives other scratch registers than `count`
- a pointer copied before it is used, and the first field named by its own name: `q = &p->x0; p->x1 -= 5;`
- corners in an array of `short`: read through a `short *q` that is set right where the first is projected; the address of the second corner is
  then kept for the call and the first test only. Where a call takes `&high[0][2]` and later reads say `high[1][0]`, the two don't share an address
- a pointer copied to a second one (`short *q = p;`) goes to a saved register though no call follows
- the matrix handed on as a local pointer (`long *m = top_matrix;`), not as the global itself
- `(x & 2 ? 1 : 0)` as a condition: `bt` to the end, `bra` to the body
- the routines of a file not in the order of their addresses, or one of them missing
- `default: break;` at the end of a `switch`: a jump to the last `break` goes straight to the end with it, and to a second jump without. Every
  instruction is the same, only that one jump leads elsewhere, so the likeness says 1.00 and not why it isn't right. Ten routines of the first
  episode's bosses have it (four came right at once) and `choose_06090B62`, `show_results`; `change_sound` leaves its loop by `break` for the same reason
- `break;` as the last thing inside the last `if` of a case, after `t->routine = ...; t->step = 0;`: the store that ends the `if` goes into the slot of its
  own `bra` to the end (`step_06093E44`). Where the `if` only counts the step up (`t->step++;`) there is none
- a second pointer to the task (`Jointed *j = t;`) in a block of its own for the last uses: a saved register more (`step_06096152`)
- `if (t->from)` where `from` is an array: its address is tested, always true, and the compiler leaves the test in
- a routine called through a pointer, `((long (*)(long, long))fixed_mul)(a, b)`, instead of by its name: the same instructions, but its address counts for one use
  more, and two addresses that weigh the same change registers. `shoot_0609203A`, `shoot_060A32C4`, `shoot_06093638`, `shoot_06092824` and
  `init_display_06004AA0` went from .92-.97 to every byte with it. The next routine in the same file may need the plain call.
  A cast on the address of a table does the same (`(long *)table + 3` for `table[1]`, `see_0609BBF4` from .55 to every byte). It is no rule of the old compiler:
  counted that way everywhere, 52 of 111 finished routines would be lost
- `i = i + 1;` instead of `i++;` in a loop over an array, and the array by its own name: the index stays an index. With `i++` the loop walks a pointer
  (`clear_0609162C`, `clear_060A37E2` from .57 to every byte)
- `if (c != 0)` and `if (c)` for a `char`: the first loads it to r2 or r3, the second to r0 (`is_past_060AB6A6`)
- `x = x - 1;` instead of `--x;`: the store stands in front of the comparison and not in the slot of the branch (`step_0609BEC8`)
- a table and an offset handed on together, `copy_later(table + 0x4e0, ...)`, without a pointer variable in between
- the order of local variables that are set where they are declared (`long *at = t->at; Hole *h = t->hole;`)
- an array used as such and not through a local pointer: the angles in `ram_0607FB58` (`.93` to `.99` in two episodes)

How the C of the game was written, and what it showed about its compiler: `docs/RULES.md` there. The settings are the profile `panzer`.

## The weapons

`src/weapon.inc` is the dragon's shots and its homing laser, 25 routines and 7,900 instructions. All of it is in C; **5 routines have the
game's code** (3 of them the constants too), the others are 0.82 to 0.99 like it, most of them different in the choice of registers. DragonRay, the
biggest (1,912 instructions), is at 0.94.

The same file is in twelve programs. In `round0`, `1`, `2`, `3`, `5`, `8` and `10` all 25 have the same instructions; in `title`,
the three demos and `round4` the three plain shots (`DragonShot`, `dragonShot2`, `DragonShot3`) are a little different. Every program compiles the
one text: `src/PROGRAM/weapon.c` only includes it, and `decomp/symbols.txt` says where the tables lie in each. `src/splash.inc`, a splash and a wave
that all twelve have too, is shared in the same way (3 of its 4 routines have the same bytes in each).

What it showed:
- DragonRay isn't optimised at all: a routine that big was too much for the compiler, and it gave up.
- `seen[2][3]` in the lasers with only the second point used, and three unused numbers in the shots: left from copying one routine to make the next.
- Sums come in two forms: `a += b`, and `a = b + a` with the scrolling first.

## The training course

`src/round0` has all 25 routines that only the training course (episode 0) has; what it shares with the others is in `weapon.c` and `splash.c`.

| File | What | The game's code |
|---|---|---|
| `start.c` | what it begins with, and the sea | 1 of 2 |
| `puffs.c` | the two explosions | 2 of 2 |
| `course.c` | the groups of targets, the score, the targets | 14 of 23 |

Lists say what comes next: which targets, how many groups, how they stand, how they fly. Each list starts again at its end. With one button held the
way goes faster, with another slower (`change_speed`), and the score goes up with the speed (`show_score`). A whole group hit one way is worth 3500, the
other way 2500, and 1000 comes on top if none got away or was run into. `drain_life` takes a point of life now and then, the faster the more often.

- `place_start` stays far off (.41): the game keeps `form` and `number` in r5 and r6 and works in r7 and r3; every form tried reuses r5.
- `show_pictures` has an empty `case 4`. The game has no code for it, ours a jump nothing goes to.
- `drain_life` loads something from the course's task and doesn't use it. Only a `volatile` does that here.

## The demonstration before the title

`src/title` has all 20 routines that the title's program has of its own. It is a film the game makes itself: several tracks each have a list
of what begins at which frame, and one more track has the sounds.

| file | what | matches |
|---|---|---|
| `start.c` | the start, the black bars, the tracks and their clock | 10 of 11 |
| `demo.c` | the sea, the dragon going by, the title's picture | 5 of 9 |

Of these, 13 have the same bytes as well. The rest: `draw_bars`, `step_06094B9C`, `draw_06094E40` and
`fade_title_picture` .97, `how_far_060950C4` .81.

The sea is moved by nearly the same routine here, in the training course, the demonstrations and the first two episodes (`step_060900A8`,
`step_06094B9C` and the one in each demonstration .99, `step_06090220` .93, `step_060901E8` .90). For the last `move_plane` the game puts the place's
address on the stack and reads through two copies of it: that is a pointer of its own whose first two members are read as an array
(`MOVE_PLANE` in `src/plane.h`), and a rule of the compiler (`GEN_OLD_VALUE` 32). What is left is the order of two constants' loads and where the
constants in the middle of the code are put; in the two episodes two variables have each other's registers as well.

## The three demonstrations

`demo1`, `demo5` and `demo8` are films of the same kind as the one before the title, so the ten routines that run one are shared: they are in
`src/film.inc` (with `src/film.h`), and the title and the three demonstrations each include it after their own start. All 70 routines of their
own are written: 57 have the same instructions, 51 the same bytes.

| Program | What is in it | Same instructions | Same bytes |
| --- | --- | --- | --- |
| `demo1` | the sea; shapes that are drawn simpler and in other colours when they are far | 11 of 17 | 8 |
| `demo5` | the sea; ships and flyers on ways given frame by frame, with fire, trails and water around them | 31 of 38 | 25 |
| `demo8` | two shapes that go along one way; the way is made a little lower at each frame | 12 of 15 | 9 |

What helped here:

- `at[0] = (*(Matrix *)m)[9]` with `m` a `long *` read from `top_matrix` once: the matrix's address is read once and then copied. With
  `(*top_matrix)[9]` it's read again each time.
- `*to = *from + down; from++; to++;` in three statements: the steps of the two pointers stay where they are. With `*to++ = *from++ + down` the
  store goes through a copy of the address.
- `demo8` passes the frame to `draw_0602374C` as it is, where the others make it a short first: that file must have seen it declared with a `long`
  (`DRAWN_NOW` in `src/enemy.h`).

What is left: the sea is the same as in the title. `draw_06094FCC` keeps the address of the distance on
the stack, here in a register. `splash_06095C64` only uses other scratch registers in the last two of its five parts. Three are a single
instruction that is earlier or later.

## The first episode

`ROUND1.PRG` has 243 routines besides the weapons. All are in C, 188 of them with the game's code and 127 also with the constants in the same places:

| File | What | Same code |
|---|---|---|
| `start.c` | the start of the episode, its water and sky | 4 of 6 |
| `burst.c` | what bursts | 10 of 11 |
| `pieces.c` | what goes off and what flies apart: pictures, parts that fall | 8 of 9 |
| `enemy.c` | the small enemies, one kind after the other | 39 of 41 |
| `enemy2.c` | more of them: a boat that sinks, a gate, what is only a picture | 34 of 37 |
| `shots.c` | what the small enemies shoot | 3 of 3 |
| `splash.c` | a splash and a wave, shared with the other programs | 3 of 4 |
| `events.c`, `skip.c` | fades, files, colours and music along the way, started by lists | 14 of 14 |
| `hits.c` | which part of the boss was hit | 7 of 8 |
| `pair.c` | two that come together, and models that move by tables | 10 of 11 |
| `props.c` | what stands along the way, and what falls to pieces there | 3 of 7 |
| `bosses.c` | the boss: the stages of the fight, how it moves in them, what it shoots | 14 of 40 |
| `parts.c` | the boss drawn part by part, what can be hit of it, what it drops or sends out | 5 of 13 |
| `fires.c` | what shoots back, and what is left where it was | 20 of 24 |
| `flock.c` | a group of six that comes from behind and swings beside the dragon | 15 of 16 |

Every kind of enemy has the same set of routines (beginning, look, move, hit, step, end, what is left of it), written once and copied with small changes.
So once one kind is right the next ones mostly are at the first try. What it took to get the first one right:

- a counter that is an array of one: `short wait[1];` and `if (--t->wait[0] <= 0) { t->wait[0] = 10; ...`. A plain `short` gives other registers;
- tables with their size, `extern Shape table[7];`. With a `char` as the index the compiler then knows that the product fits in a byte;
- `for (i = 0; i < 12 && table[i] <= n; i++) ;` for a search, not a `break` in the loop;
- `Motion *m = &t->motion; m->speed[0] += m->pull[0];`, a structure and not an array of numbers;
- a routine that does nothing with a result of the last call still has `n = f(...)`, which keeps that call a `jsr`;
- `if (++t->now >= 7) t->now = 0;` is one expression: the 7 is loaded before the count is raised. `t->now++; if (t->now >= 7)` loads it after;
- `ram_0607CF48.flags |= 8;`, the global itself, loads its address before the parameter is moved to its register; `Way *w = &ram_0607CF48;` loads it after.
  In the main program 13 of 14 routines that were tried want the pointer, the other takes either;
- the last `case` often ends without a `break`: `if (...) { ...; break; }` and then `}`. With another `break` behind it there is one jump too many
  (the six movers in `flock.c`, the movers of `foes.c`, `shoot_0609A46C` in the fifth episode, `rush_060A7E2A` in the first). Where the game has the jump, the `break` is there;
- `if (p->last) t->last = p->last; else t->last = ...;` instead of `?:`, and three ways to go in one structure, `typedef struct { Path a, b, c; } Paths;`.

- what a body does to whoever it hits is set by an inlined routine, `harms(Body *b, int how, int power, long *from)`, with a test of `from` in it:
  where 0 is handed over the compiler drops the test, but not without a trace;
- the bits of a group (`is_there : 1, is_hit : 1`) are real bit fields in 32 bits, stored by Hitachi's `_bfslu` at `060A7F50`;
- a store and the next one may be one statement, joined by a comma: `*(short *)0x25e25002 = c, registers->table = ...;`.

The boss has seven stages, `step_06091D48` to `step_06096C10`, one text with other numbers: how long it lasts, which of its five pieces are there, and the
points for the time left, three for each frame and a sum of its own: one statement, `ram_06082938 = t->total = t->score + t->parent->time * 3 + n;`. What is
left are calls to routines of the same file that aren't written yet (`jsr` for `bsr`), and constants that lie elsewhere because of it. With stand-ins
in their place every instruction is the game's. The five pieces are members with names of their own: as an array, `pieces[5]`, a 0 isn't taken from
the register the register that holds one.

More stages came later (`060915BC` is the first, `06097894`, `06098368` and `06098F20` the last ones), and how the boss moves in each. What they showed:

- turning towards a direction is the macro of `steer.c`, with `if...else` inside. As an expression with `?:` it is far off;
- moving a number towards another by a step is a macro as well, written so that the step stays in the instruction: `a += -(by)` and `a -= -(by)`;
- a value kept on the stack and read again, though registers are free: `long x; *&x = m->at[0]; if (*&x < from || *&x > to)`. For the matrix
  of a part it is `Matrix *volatile top`. Whether the original said it like that isn't known; it gives the same code;
- `t->total > 1 ? (ram_06082938 = t->total) : (ram_06082938 = 1);` loads the address in both branches;
- the structures are in `src/boss.h`, as `bosses.c` and `parts.c` share them. Where the original parted its files here isn't known.

- its spheres: `for (i = 1; i < 13; i++) { ...; if (1) set_sphere(...); }`. The last call was in a block of its own, probably from a macro: only then
  its `i * 4` is a value for itself. `draw_0609A838` is whole with it;
- what happens when a part is hit is the same text each time, a macro: a sound, a flash, 6 or 12 points of harm, and the sum for the gauge.
  `step_06091884` and `step_06091EF8` are the same instruction for instruction, for the first stage and the second, and so are `step_060961F4`
  and `step_06096DD4`. The stages differ in what a hit on the body counts against (`HURT_KIND`) and in which pieces still count for the gauge:
  all four, three when the claws are gone, and in the end the body alone (`COUNT`);
- how much a piece can still take is an array of one too: `t->life[0] -= 6;`. Where two `case`s end alike and the compiler joins them, only then the
  second one still loads the offset twice. `flock.c` has more of them (`long flies[1], left[1]`);
- where a body was hit is a member of its own, `long touched[3]` after the sizes, and `long *hit = body->touched;` is made before the flash is;
- `step_060910E8` is what the boss is carried by: it makes the 42 bodies, and hands the boss from one stage to the next when `now.is_there` says so;
- how it flies is mostly right with the way itself, `ram_0607CF48.speed`, and not with a pointer to it (`06096902` whole, `060944AA` nearly), though
  other routines of the same file want the pointer;
- `long *player = ram_0607FB70;` at the top of `step_06093452` gives every register right; with the global itself two are exchanged.

The routine that says how a body can be hit takes a number for the kind and not the bits, and has a `switch` in it: `case 0: how = 4; case 1: how = 6;
case 2: how = 8;`. It is always called with a constant, so nothing is left of the comparisons, but the numbers of the other cases still lie in
registers that nobody reads. In some routines the code fits `how`, in the others the case itself stores the bits (`can_hit` and `part_can_hit` in `parts.c`).

Not solved: which of several constants get a register (`0609A594`, `0609AA2C`, `0609B4D4`), whether the fifth argument of `add_target` is pushed before or
after the fourth is loaded, and the two loops of `step_060910E8`, where the game counts `i` and `i * 4` side by side. The registers in
`switch (t->parent->bodies[t->b.which]->hit.c)` were a rule of the compiler (`GEN_OLD_RANK` 2048 in saturn-shc).

A file starts at an address that is a multiple of 4. So a routine at any other address isn't the first of its file: `060A0480` to `060A1914` are one file,
though they are in `props.c` and `fires.c` here.

`fly_0609BE68` in `pair.c` (1,106 instructions: a flight of twelve legs) looks as if no optimiser had seen it: every value is read from the stack again.
The old compiler gave up at that size (`MDL_USES` in saturn-shc), and `step_06093B90` in `bosses.c`, 1,051 instructions, is still below the limit.
`fly_0609C7A0`, right after it, wasn't on the map: only a table points to it. A `bsr` of ours that is a `jsr` in the game, to a near routine of the
same file, showed that 1,492 bytes were missing between the two.

A `case` that only jumps (`case 1: while (...)` or `case 1: break;`), with the one before running into it, showed a rule of the compiler: the
comparison goes straight to where that jump leads (`PEP_OLD_JUMP` 512 in saturn-shc). Three routines in `fires.c` came right with it and two
nearer; none was lost.

In `main` limits are sometimes values of their own: `long near = 128; volatile long far = 0x7d000;`, in that order, made `project_06026858` right to
the byte. The counter as an array of one is a habit of whoever wrote the episodes: of 164 open routines in `main` one gains by it.


## The second episode

Forms of C found with these files:

- What a body does to what it meets is one macro, `HARMS`, that takes the place it comes from, or nothing. With `(long *)0` it gives the game's registers
  for the three zeroes; zeroes written out don't.
- `i = 7; do { ... } while (--i >= 0);` is a loop without the jump to its test. A `for` has the jump.
- The larger of two things is a macro that writes its expression twice: `(x) < (n) ? (n) : (x)`.
- A byte that is an array of one, `t->life[0] -= damage(b)`, is read after the call. A plain member is read before it.
- The place in a matrix `long m[12]` is read as `(*(Matrix *)m)[9]`. `m[9]` alone keeps an address for each of the three (`place_eye_0600FE3C` got its bytes
  this way, the worms' drawing went from 0.82 to 0.86 and from 0.88 to 0.91).
- `for (c = colour; c < colour + 7 && 1; c++)` starts with the jump to its test. Without the `&& 1` the test is made once more in front.
- A long routine may have no more than 251 uses of common expressions, or it isn't optimised at all. So a long one that is optimised in the game says
  something about its C: `draw_06094504` had 253 with a variable for the last part's number, and has 238 with the number itself.
- `p->at[i][3] - p->at[i][0]` is the way from one point of a line to the next; with `p->at[i + 1][0]` the address goes to the stack as well.

`ROUND2.PRG` has 209 routines, 29 of them the shared ones above. In C so far, 185 routines, 131 with the game's code and 96 with the same bytes:

| File | What | Same code |
|---|---|---|
| `start.c` | the start of the episode, its water and sky | 3 of 4 |
| `hummer.c` | a haze over the sea; the last small enemy, which can be heard while it is there | 11 of 14 |
| `worm.c` | two worms, one of ten parts and one of five: what they throw, and how they break | 20 of 35 |
| `path.c` | lines of points, such as a worm: each point follows the one before it, and waves run along | 3 of 7 |
| `snake.c` | a long worm whose two ends open | 1 of 4 |
| `bee.c` | the first small enemy; a place on a curve, and which way the curve goes there | 8 of 11 |
| `puffs.c` | smoke, splashes, falling pieces, colours | 8 of 11 |
| `large.c` | a large one with a gauge of its own | 12 of 17 |
| `swarm.c` | what is shot at the dragon, and the small ones that come by many | 12 of 15 |
| `smoke.c` | puffs that other files add, and how they go on | 11 of 16 |
| `divers.c` | four that come up over the water and dive at the dragon | 12 of 15 |
| `flyers.c` | smaller ones that fly, and one that rides | 30 of 36 |

The enemies share `src/enemy.h`: the first 14Eh bytes are the same for each kind. What these files showed:

- **Two of the game's macros are lists joined by commas.** A picture that moves is started by one expression of seven stores,
  `(m->moments = p, m->count = n, ... m->unknown_01 = 0)`, and three numbers are copied by another, `a[0] = b[0], a[1] = b[1], a[2] = b[2]`. Two
  loops give it away: the compiler writes out two rounds of a loop only if its body has nine statements or fewer, four otherwise. With
  a semicolon after each store there were four rounds, with commas two, as in the game. `PLAY` and `GO_ON` aren't such lists.
- A loop whose rounds can be divided by three is written out three times (`step_06093590`, 24 rounds), if its body has nine statements or fewer.
- A 0 in a macro's braces and another after them are loaded apart: a rule of the compiler, found in `break_06098978`.
- Some parts are inlined routines and not macros: the colour of a splash is chosen by one that takes a `short` (`step_0609100C`), and what can be hit
  is told by one in `step_06093E2A`, while its sister `step_06093C20` needs the macro.
- A loop that counts down is a `do ... while (--i >= 0)` in some places: it has no jump to its test (`init_06097360`).
- What `t->what = what` stores is extended first if the parameter is an `int` and the field a `short` (`do_06097000`).
- In `show_0609E004` and `hide_0609E046` the switches of the display are set by `|=` and `&=`, not as bit fields: those need a call of the library.
- A curve through three points is mixed from them by `dot2` with `n` and `512 - n`, 512 being the end.
- Calls tell where a file ends: `break_06092768` reaches a routine 2,300 bytes further on by `jsr`, so that one is in another file (`smoke.c`). In one
  file it would be `bsr`.
- A table's size matters twice: for `long t[8][3]` the offset fits in a byte, and `exts.b` follows the product.
- Angles that a routine works out for itself are `short a[3]` in some routines and a structure with `x`, `y` and `z` in others: `a[1]` of an array is
  read through a register (`mov r15,r2 / add #2,r2`), `a.y` directly.

## The third episode

`ROUND3.PRG` has 350 routines, 46 of them the shared ones above. In C so far, 320 routines, 243 with the game's code and 183 with the same bytes:

| File | What | Same code |
|---|---|---|
| `start.c` | the start of the episode, and the ground, a plane that turns with the view | 3 of 3 |
| `puffs.c` | puffs that stay with something, fly, or fall into the water | 4 of 6 |
| `fires.c` | what is thrown: how it is drawn, how it burns | 11 of 17 |
| `hull.c` | what is drawn by how far away it is; things in a row beside the way, each of which puts up the next; a model whose every face can be hit | 5 of 8 |
| `bursts.c` | two sprays, pictures where something was hit, and a burst of fourteen that flies on | 3 of 7 |
| `guards.c` | one to three foes that stand together, and the balls that they throw | 2 of 10 |
| `body.c`, `parts.c` | the boss, drawn part by part as tables say, picture by picture | 58 of 68 |
| `stages.c` | what the boss does, stage by stage: how it comes and jumps from one side of the way to the other | 26 of 33 |
| `falls.c` | how the boss comes, how it loses its halves, and goes on without them | 10 of 12 |
| `come.c` | what the boss throws up when it comes | 6 of 8 |
| `hits.c` | where the boss can be hit, its eyes, and what flies off it | 20 of 26 |
| `small.c` | a large one: how it comes, leg by leg, is shot to pieces, falls and sinks, is drawn in thirteen pieces and can be hit in seven places, shoots by a list of orders, and sends others out; a splash, what stands along the way until it is hit, one with eight places to aim at, lines of light | 20 of 33 |
| `paths.c` | how those that it sends go: seventeen ways, stage by stage; some go round it, and then round the dragon | 16 of 17 |
| `foes.c` | the first foes: one that goes around in a rectangle, ones that go past the dragon as their list says, ones that fly in, shoot and bend away, pairs that circle each other | 57 of 68 |

- The boss's routines show where files end: `falls.c` calls `go_06095352` by `jsr` though it is near, so it is a file of its own, while in `body.c`
  the calls are `bsr`.
- Going on to another stage is a macro with two variables, first the routine, then the boss: only so does the routine's address go to r5.
- `Motion *m = (Motion *)t->at;` with `m->speed[0] = (0x1e00 - m->at[0]) / t->wait;` gives `neg r1,r1 / add r5,r1`; with a plain pointer to
  numbers it is `sub`.
- Turning to an angle has its assignment inside the comparison: `((left = (to - t->aims + t->turning) & 0xfff) >= 0x800 ? left - 0x1000 : left)`.

- A struct of a single `short` is copied through its address, `mov r2,r3 / add #2,r3 / mov.w @r2,r1 / mov.w r1,@r3`; a plain `short` goes through r0.
- The two longest routines, `step_06095430` and `step_06096EA8`, kept all their variables on the stack; they showed how the compiler counts for such routines where constants go.
- `lose_0609BED2` is called by `bsr` from the beam `step_0609C290`, so the four routines that start the boss's lists are in `fires.c`. With them gone from `parts.c` its last routine came right to the byte.
- `add_child((char)0, …)`: the 0 then isn't the one that the routine keeps in a register for its other zeros. Elsewhere it is a plain 0: with `NULL` everywhere 34 routines get worse and none better.
- A colour that is made of `t->age` three times reads the field three times in C; with the age in a local the sum is made in another order.
- The foes of `foes.c` all share the same few pieces: wait, go on, speed up, and one move per leg. Written as macros, ten of the movers came right to the byte as soon as the last `break` stood where it should.
- `if (a) { if (b) … }` and `if (a && b) …` aren't the same: with `&&` a pointer that both read is loaded once, nested it is loaded again (`step_060A3D44`).
- A `break` in the middle of a routine can't be judged by the likeness alone: without it seven routines came out more alike, but their jumps showed that the game has it. Only the last one of a `switch` is free.
- A last case that ends `if (--t->wait <= 0) { …; break; }`, with the `break` inside, jumps past the lone jump at the end; with it behind, to that jump.
- The large one is drawn three times over, whole, torn and from other shapes; `draw_060A9804` and `draw_060AA804` are the same 692 instructions with other addresses.
  In its loop over the seven places, `if (1) { …->is_hit = 0; …->tests = 1; }` as a block of its own gives the game's way of finding the place anew; without the block a running offset is kept instead.
  That holds for these loops alone: tried in 15 other files it made one routine better, by a hundredth; three that matched stopped matching, and two more no longer matched to the byte.
  (`limbs.c` and `shells.c` of the fifth episode weren't measured: they took too long.)
- Where as many calls go to `push_matrix` as to `pop_matrix` and only one of them can stay in a register, the game keeps `pop_matrix`, ours `push_matrix` (the large one's
  three drawers, `draw_0609B61C`, `draw_0609B3FC`). In the two short ones the game's choice comes out as soon as `n` lives to the end of the routine; what kept it alive isn't known.

## The fourth episode

`ROUND4.PRG` has 215 routines, 30 of them the shared ones above. In C so far, 181 routines, 132 with the game's code and 88 with the same bytes:

| File | What | Same code |
|---|---|---|
| `start.c` | the start of the episode, and its files, the ground and the sea behind it | 4 of 5 |
| `memory.c` | memory for one with many parts | 2 of 2 |
| `puffs.c` | puffs that stay with something, go along with the dragon, or fly | 3 of 5 |
| `foe1.c` | the boss's parts: three behind it, two sides of five; how it falls apart | 22 of 23 |
| `lead.c` | two that go before the dragon along lists, and their sound | 7 of 7 |
| `foe2.c` | one shown simpler the further away it is, hit by its triangle | 2 of 5 |
| `foe3.c`, `foe4.c` | five kinds that are only shot at; one that rises | 23 of 28 |
| `foe5.c` | four kinds more, the last loses its sides | 21 of 26 |
| `foe6.c` | the last kind, and what it shoots | 10 of 12 |
| `scenery.c` | things drawn by how far away they are | 5 of 6 |
| `beam.c` | a beam, as the sixth episode has one (`src/beam.inc`) | 0 of 2 |
| `blocks.c` | a block that is drawn by its edges | 0 of 2 |
| `pieces.c` | pieces that fall | 2 of 3 |
| `comes.c` | the boss comes, goes past the dragon and turns to it | 3 of 4 |
| `acts.c` | what the boss does next, act by act, and how it loses its parts | 5 of 7 |
| `turns.c` | what it does in turn on ways of its own: throws with one hand, the other or both, or sends out a side of five | 0 of 5 |
| `thrown.c` | a large ball that it throws; it can be shot down | 0 of 1 |
| `trail.c` | the line of fire behind that ball | 0 of 1 |
| `drawn.c` | the boss drawn, once still and in twelve movements that are read from tables frame for frame | 3 of 13 |
| `jointed.c` | the boss's bodies: where they are, what hits them, where they can be aimed at | 19 of 24 |

Most were right at the first or second try, with what the other episodes taught. New:

- **The first bit field of the game.** What `foe1.c` has lost is told by single bits of a word at 64h: `mov r14,r0 / add #101,r0 / mov.b @r0,r0 / tst #2,r0`.
  A `char` with `& 2` gives `mov #101,r0 / mov.b @(r0,r14),r0`. All thirteen such routines came right with it.
- **An `if` with two empty halves**, `if (group == 0) { } else { }`, leaves its test and no branch. It stands in four `hit_` routines,
  `if (group == 0) ;` takes other registers.
- A table at a fixed place whose element isn't 2, 4 or 8 bytes long is reached by its bytes, `&((char *)table)[(char)((char)n * 24)]`:
  the product is extended again. The main program has it too (`PICTURE`).
- Four distances copied to the stack are an array with its values (`long far[4] = { 0x9600, ... }`), not a struct that is assigned.
- A routine that ends by jumping to another, and returned early before, has an ending behind it that nothing reaches. Two of them had been
  listed as routines (060A1DCC, 060A2472).
- Two angles handed over are a struct (`angle->a[1]`): `add #2,r2 / mov.w @r2,r1`, where an array gives `mov.w @(2,r2),r0`.
- Rounds can be written out by hand, `i = 4; FROM(i) i++; FROM(i) i++; FROM(i)`: the number goes up between them (`shoot_060A24C0`).
- `return;` after an `if` in a case, where the others have `break;`, keeps a `bra / nop` of its own (`step_060A3570`).
- A member that is written out each time (`t->models[i]->x = ...`) is loaded each time; through a pointer variable, once. `step_060A3430` and the boss's
  sixteen bodies are one way, the boss's `hit_` routines the other (`Body **b = t->bodies;`).
- One bit asked for with `== 1` gives `tst / movt / add #-1 / neg / cmp/eq #1`; asked for alone, `tst` and a branch.
- A count that is loaded again each time though it was just there (`mov.w =0130,r0` twice in a row) is an array of one, `t->life_a[0]--`; as a plain member
  its distance stays in r0. The boss's first life is one, its other two are plain.
- Places that are loaded one by one from fixed addresses are variables of their own, not an array of structs.
- `rotate_top_x`, `_y` and `_z` take a `short`, as their own definition in `matrix.c` says. With `int` in the header an angle that is kept in a register went over
  without `exts.w`.
- Three numbers taken from a place go over through a pointer to them, `long *from = b->touched;`, declared after the one they go to.

The boss's five turns (`turns.c`, 5,200 instructions) are two patterns, each written once as a macro; every instruction of them is accounted for. Open in them:

- Six tables are used equally often and four or five get a register. In which order isn't explained; the two turns of one hand differ in it, though they differ
  in nothing else than what they draw and call. Neither the order of the declarations nor that of the local variables matters.
- `t->is_d = 0` is written as `and #239 / or #0` while the same 0 stands in r13, as in `init_06096CA8` and in round 1's `step_060910E8`. Elsewhere,
  `step_06095B58` for one, such a 0 is taken from its register. What decides isn't known.

The corners of a beam are four `long` that are read as pairs of `short` through a cast, `((short *)corner)[k]`: then the address of a corner that is read twice is
kept, which a struct's member never does. The sines at 200000h and the cosines behind them are two members of one struct at that address.

The boss's twelve movements are some 7500 instructions, and all alike. A small script read them from the machine code, call by call, and wrote the C. What was
left over was the same everywhere, the type of one argument (`short frame`) and one rule of the compiler: an index that is kept on the stack is never
added by `@(r0,rN)`. With both, three of the twelve are the game's byte for byte and the others differ in which register holds which routine's address.

## The fifth episode

`ROUND5.PRG` has 209 routines, 33 of them the shared ones above. In C so far, 182 routines, 100 with the game's code and 59 with the same bytes:

| File | What | Same code |
|---|---|---|
| `start.c` | the start of the episode, and six puffs one after the other | 3 of 3 |
| `sea.c` | the ground, a plane that turns with the view | 3 of 3 |
| `ruin.c` | twenty puffs that fall together | 0 of 1 |
| `swarm.c` | small ones that fly along a curve and leave puffs behind; shades by distance | 5 of 9 |
| `puffs.c` | puffs drawn nearer than they are, and rings where the way is broken | 2 of 5 |
| `curves.c` | five flyers that come along curves; the large flyer: its start, its first ways, and its four turns round the dragon while it loses its three guns | 7 of 11 |
| `carrier.c` | the large flyer: how strong it still is, how it is drawn, what it loses | 4 of 6 |
| `paired.c`, `divers.c` | a large one in two halves, one file in the game: what it does, where its bodies are, how it is hit; one that flies along its way, one that flies past, one that goes half round to either side, and two that dive | 2 of 10 |
| `guns.c`, `wings.c`, `rings.c`, `sounds.c`, `sights.c` | guns that turn, wings, a ring, a sound, a mark on the screen | 3 of 6 |
| `shells.c`, `shell2.c`, `darts.c` | a pair of guns; shells that fly at the dragon; one that bursts into eight lines; a large one with ten bodies, and small ones that fly in a row; two flights that come ahead | 13 of 28 |
| `fuse.c` | one puff with its sound | 1 of 1 |
| `ways.c` | how the small flyers go, and when they shoot | 13 of 17 |
| `aims.c` | two that fly round the dragon, one from either side, and send another; one that goes along before it from turn to turn; where the small flyers go next | 4 of 7 |
| `pieces.c` | what falls off the large flyer's tail and comes at the dragon: a large piece that shoots back, and two that swing about their way | 1 of 3 |
| `hull.c` | the flyer with the doors: what it does, how it is drawn and what can be hit | 0 of 2 |
| `bombs.c` | a moving picture that flies straight on and can be shot (`src/bomb.inc`); two of the large ones have the same routine, each in its own file | 2 of 2 |
| `smoke.c`, `sparks.c` | smoke, sparks | 7 of 7 |
| `shade.c` | a shade by distance, and a thing of many parts that is drawn in it: each part, what hangs from it, the next one beside it | 2 of 2 |
| `raid.c` | what shoots twice and three times at the dragon as it goes by | 4 of 7 |
| `drops.c` | something that comes down into the water; six shots, one every sixth picture, and what each of them does; the flyer they come from and how it is drawn | 4 of 6 |
| `blasts.c` | the large explosion, a script of fifty steps | 1 of 1 |
| `limbs.c` | rows of scenery that stand upright on the ground, twice; a large one and everything on it, and the four rows it is drawn with: how it goes, its body, three pairs, two arms and two guns, how they swing and shoot, and what is drawn of each from far off | 14 of 28 |
| `legs.c` | two ways to go, in straight legs | 1 of 2 |
| `lost.c` | the large flyer turns round and loses a part; the last stage before it ends, when its ring turns five times over; how it ends; another way to go | 2 of 4 |
| `beast.c` | the large one of four parts and six limbs: what it does, how it is hit, how each limb is drawn and smokes, and the nineteen legs of its flight | 1 of 4 |
| `turner.c` | one that turns towards the dragon by three speeds, and its six shots at a time | 1 of 2 |
| `tail.c`, `breaks.c` | something falls off a tail; what breaks one after the other | 0 of 2 |
| `shades.c` | another shade by distance; nine shots of the dragon | 2 of 2 |

- Jumps through a register can stay inside a routine: where a `switch` is over 4 KB away from its table the compiler writes `mov.l =table,r3 / jmp @r3`. The disassembler took these for
  calls at a routine's end and split 27 routines that way; it now looks at whether the stack frame is still there. The long ones are whole again (`step_0609FDB4`, `step_060905B0`, `step_06095430`).
- In a routine with more than 250 uses nothing is inlined, so what stands in its code several times over was a macro there (`step_060905B0`, 1,780 instructions).
- The sound macro is `if (1) { ... }` everywhere, not a bare block: its zeros are then kept apart from those around it. 22 routines came nearer,
  four of them all the way.
- `t->life[0] -= 6;` in one case of a `switch` and `-= 12` in another, where the field is an **array of one**, loads the offset a second time before the
  store that both share. A plain field loads it once.
- Two places of three longs each, one worked out from the other, were one array of six in `step_060AD304`: .70 with two structs, all but the same with one.
- `exts.w r7,r0` where ours had `exts.w r7,r3 / mov r3,r0`, for a zero stored in `hit_060925CE`, `hit_06097A1A` and `hit_0609FE4E`, was the compiler: every case of a
  `switch` but the last stores through an ending they share, and there the value goes straight to where its copy would have gone (`PEP_OLD_MERGE` 8 in saturn-shc).
  Five routines came right by it, two more to the byte.
- **A constant loaded at the start and never used** is what is left of an inlined helper. `place_060A23CC` begins with `mov #8,r8`: the 8 is that of `case 2: b->place.c = 8;`
  in `part_can_hit`, where the kind given was another. With the lines written out the routine was at .44, with the helper at .96.
- A helper also shows in `mov #4,r5 / exts.b r5,r0` where a 4 is put into a char, as in both divers (.92 to .96).
- **Three copies of an address before a call**, `mov r13,r6 / mov r13,r5 / mov r13,r4 / mov.l r13,@r15`, are an inlined helper that takes a place as a struct `{ long x, y, z; }` and hands
  on its three parts. With `long at[3]` there's one copy. `step_0609AE06` and `step_0609B410`, the same flight from either side, came from .89 to all but the same and the same.
- **Sounds without a register for the counter**: `mov.l =last_sound,r4 / mov.w @r4,r4 / add #1,r4 / mov.l =last_sound,r3 / mov.w r4,@r3` was the compiler too (`GEN_OLD_POST` in
  saturn-shc). It's in `DragonRay`, in every program, and in the long routines of the second, fourth and fifth episodes.
- **A routine that keeps everything on the stack** wasn't optimised, as more than 250 uses were counted in it; what is used in several blocks counts once for each. Where the C is right but
  ours is optimised all the same, blocks are missing: `if (1) { COPY(a, b) }` around each copy of three longs took `shoot_06097370` from .25 to .89, with about 100 uses before and over 250 after.
  It isn't a rule for every copy: put into `COPY`, `ADD` and `FROM` themselves it cost ten routines their match. Besides this one only `go_06090934` and its twin `go_060996CC`
  (.58 to .65) and the second difference in `step_0601B890` (.96 to .98) want it.
- A loop that ends at `table + 0xF4`, above where it starts, and so never runs: `for (i = 13; i > -1; i--)` over `extern Spot t[14]`. The limit is the address of `t[-1]`, and the offset
  -12 of a table of up to 255 bytes is an unsigned char: 244. It's **a fault of the compiler that went out with the game**: the third of the four rows in `step_060ADDCA` and in `step_060AD5C0`
  is never drawn, though its places and pictures are on the disc. The rebuilt compiler makes the same mistake now (`MDL_OLD_TEST` in saturn-shc). A port has to choose: leave the row out as the game
  does, or draw it as it was meant.
- `step_060A4E7E` (1,627 instructions) and `draw_060A3A4C` (2,024) keep everything on the stack because they have too many uses to be optimised. A helper there has to be a macro with a local of its own,
  and the copies of three longs stand in blocks (`if (1) { ... }`), without which ours stays just below the limit. What's left of the first is one sum, `x + 0x8c00`, fifteen times over: the game adds the
  number to the value and ours the value to the number.
- Long scripts come right at once when every step is written plainly: `step_06094628` (948 instructions) and `step_0609530C` (1,258) were at .94 and .98 the first time. What took the
  first from .94 to .98: three fields and not an array for what is hit, and the kind read into an `int` before it is compared twice.
- A sine whose table lies in a register or on the stack while the cosine's address is loaded anew is `*(long *)((char *)((Table *)0x200000)->at + ((a & 0xfff) << 2))` beside
  `*(long *)(((a & 0xfff) << 2) + 0x201000)`: `aim_0609BA48` and `aim_0609DF8C` went from .71 to .88 with it. It makes `step_0609E37C` worse, which loads both each time.
- `{ short *up = &angle[0]; *up = -*up; }` is `mov r11,r2 / mov.l r2,@r15 / mov r2,r1 / mov.w @r2,r3 / neg r3,r3 / mov.w r3,@r1`; `angle[0] = -angle[0]` is three instructions shorter
  (`step_06091634`, whose other differences are the order of instructions after two of its pools).
- Open: a 0 put into a bit field is `and #239,r0 / or #0,r0` in `swing_06092B04` and `init_06096CA8` although a register holds 0, and comes from the register, by way of
  `_bfslu`, in `hit_060986B8`, `step_06094014` and ten others. Writing it out everywhere makes those worse.
- `step_0609A804` keeps 85 and 32 in registers through its `switch` and not 16 and -5, which are used as often: ours takes the other two. Without them it's .97, so that choice is all that's open.
- A loop to 9 written as `i < last`, with `last` a local, isn't the same as `i < PARTS - 1`: the old compiler steps nothing in a loop whose limit it doesn't know
  (`MDL_OLD_IV` 262144). `place_0609438E` went from .80 to .98 with the number.
- In the weapons: `t->angle[0] -= n;` and not `= t->angle[0] - n`; the three sums of a trail joined by commas; `f->speed = (f->speed += -128) > 0 ? f->speed : 0;`.
  `lockon_lock` and its brothers went from about .78 to .94, the shot's pictures from .60 to .88 and from .83 to .99.
- The large flyer's nineteen bodies are an array of structs with one pointer each: the address of the array is worked out again for every one,
  `mov.w =00d0,r3 / add r14,r3 / mov r3,r5 / mov.l @(48,r5),r5`. An array of plain pointers doesn't do that.
- `*(long *)((char *)top_matrix + 44)`, read through a cast, goes straight to the argument's register; `(*top_matrix)[11]` goes through r3.
- `if … else if …` with a `return` in each gives other scratch registers than a row of `if (…) return …;`.
- What is copied from a local struct through a pointer to it has its address worked out for each part: a macro that was given `&m`.
- A routine can come out in another order because of what stands **before it in the file**: the seven routines that shoot matched, all at once,
  when they were put behind the ones that precede them in the game.
- `mov r14,r2 / add #116,r2 / mov.l @r2` for a pointer at 74h, where a plain field would be read with `@(r0,r14)`: a struct whose only member is
  an array of one pointer. In the same way a short beyond 30 bytes that is reached through `add` is a member of an array, and one reached
  through r0 is a field of its own.
- A sprite that is entered in the list to be sorted takes its pointer to `drawn` after the point has been projected, and the last step has a
  second pointer, `Drawn *e = d`. That decides the registers of the whole routine.
- The task that `add_task` returns is kept in a local even where nothing is done with it: without that the call is the last thing in the routine, and
  becomes a jump.
- `if ((t->left -= d) <= 0)` tests what was just stored; `t->left -= d; if (t->left <= 0)` reads it back.

## The sixth episode

`ROUND8.PRG` has 183 routines, 30 of them the shared ones above. In C so far, all of the other 153, 129 with the game's code and 113 with the
same bytes:

| File | What | Same code |
|---|---|---|
| `start.c`, `sea.c` | the start of the episode, the sea and its waves | 3 of 4 |
| `beam.c` | a beam from one of three places of whoever sends it | 1 of 4 |
| `tail.c` | lights that are carried along, let go, and fly at the dragon with a tail of seven | 0 of 3 |
| `puffs.c` | what goes off, falls, drips and flies apart | 10 of 13 |
| `swarm.c` | a large one, the eggs it lays and the small ones out of them | 17 of 22 |
| `smoke.c` | smoke, and the spray of what flies low | 4 of 4 |
| `path.c` | what goes along a path of four parts | 4 of 4 |
| `fires.c` | what can be hit of a large thing built of triangles and boxes | 4 of 6 |
| `foe1.c` to `foe8.c` | eight kinds of small enemies; what they share is in `foe.h` | 62 of 65 |
| `armed.c` | one with six arms that open and close | 20 of 25 |
| `loads.c` | colours and pictures that are copied or unpacked when their time has come | 3 of 3 |

The eight small kinds are made alike: a beginning, a step, a look, what happens when it is hit, and an end. With the first one right, most of the
others were right at once. What was new:

- What a kind of enemy keeps for itself is an array of `short` at the end of the shared struct, `t->own[1]`, not fields with names. Three routines
  of the second episode are right with it too.
- `do { ... } while (++i < 9);` and `for (i = 0; i < 9; i++)` are not the same, though the number of rounds is known: a `for` of which two or three
  rounds are written out keeps a jump to its test, and only the `do` has none. With that in the compiler's rules (`MDL_OLD_DOWN`) three routines of
  `armed.c` came right, one of the first episode's boss, and the nine pictures of `step_06091AFC` went from .43 to .97.
- Far and near: `if (at[2] <= 0x6400) DRAW(near) else DRAW(far)`, each with variables of its own.
- Two bits at a time, `struct { unsigned short a : 2, b : 2, ...; } arms;`, are set by `_bfswu` and read by `_bfxwu`, except the lowest of a byte.
- `Motion *m = (Motion *)t->old_at;`, a pointer to a struct that holds the array, keeps `@(4,r14)`; a plain `long *at` is added to first.
- The size of a table in its `extern` counts: below 256 bytes the product of the index is made a `char` again (`exts.b`).
- `t->step = 3; return;` in a `switch`, where `break` gives another jump.
- `add_child((Body *)0, ...)` loads its own 0 and doesn't share it. So does the last argument of `draw_0601D4E8`, here only if it is a `float`.
- A table with values of its own inside a routine is copied from the file's constants. `tools/match.py` now compares those with the game's too; two
  tables in `round2/path.c` had guessed numbers in them that no comparison had shown, and have the right ones now.

What is left has a few causes that come back: which of two constants that are used equally often gets r12 and which r13 (`shoot_06093638` and its
like in three programs), a jump to a jump that the game keeps in the `hit_` routines (five of them .98), and the longer drawing routines.

## The last episode

`ROUND10.PRG` has 147 routines, 29 of them the shared ones above. In C so far, all of the other 118, 83 with the game's code and 73 with the same bytes:

| File | What | Same code |
|---|---|---|
| `start.c` | the start of the episode | 2 of 2 |
| `path.c` | lines of points, as in the second episode | 2 of 6 |
| `serpent.c` | the long ones: how they come, throw, swing, break and are drawn | 37 of 56 |
| `large.c` | a large one, and what it throws | 18 of 25 |
| `smoke.c` | puffs | 9 of 14 |
| `guards.c` | the small ones around the large one, and one drawn twice as large | 14 of 14 |
| `ground.c` | the ground below, drawn by the scroll planes | 1 of 1 |

About a third are near copies of routines of the second episode with other numbers, so those were done first. What was new:

- `serpent.c` looked like two files at first. A `bsr` from one half to the other says that it is one, and three routines came right as soon as they were put together.
- A switch of the display followed by a picture that moves is one list joined by commas as well (`SHOW` in `src/enemy.h`).
- `if (a) { if (b) ... }` reads a table's entry again for the second test, `if (a && b)` doesn't (`forget_06097754`).
- An angle that turns towards another, but not faster than so much, is written out with the place in memory named each time, and no variable
  (`go_060956C8`, 833 instructions, was 0.99 like the game's at the first try).
- An array that nothing uses is left in some frames (`draw_06096D30`): `long unused[12]` explains their size.
- `switch` has empty cases: `case 0: break; case 6: break;`. The old compiler leaves one comparison of them without a branch (`hit_0609A3A6`).

## The Sega logo

`SEGALOGO.PRG` has three logos and shows one of them. In C, 5 routines, all there are, 1 with the same bytes:

| File | What | The same code |
|---|---|---|
| `start.c` | which logo is shown | 1 of 1 |
| `logos.c` | the three logos; the first two are one routine (`src/logo.inc`). With four buttons held while it turns, the logo stays and can be looked at from all sides | 0 of 3 |
| `words.c` | the words below it | 0 of 1 |

- `registers->bgon |= 1; changed = 1;` as two statements takes the game's registers, and so does `registers->bgon = registers->bgon & ~16, changed = 1;` as one.
  With a comma after `|=` or two statements after a plain `=` another register is chosen first. It settled `show_0609E004` of the second episode.
- In `words.c` the four priorities are stored from a `short` that holds the number.
- Open in the logos: which of two addresses used as often gets a register (`rotate_top_x` in the game), `turn_light(l->x, l->y)` whose second number the game
  reads through an address of its own, and the last store of two cases, which the game shares.
- `clip_06007070` of `area.c` copies corners as `mov.l @(12,r15),r3 / add #2,r3`: a corner is two structures of one short each, not two shorts.

## What the Xbox shows

The game is also on the Xbox, on the disc of Panzer Dragoon Orta (`PD1.xbe`), made from the PC's version of the same source. It was compiled
**without optimising**: each statement stands by itself, every local variable has its place in memory, and `do { } while (0)` of a macro leaves
its test behind. So it shows how the C was written, which is what's left to guess here. `tools/xbox.py` finds which routine is which
(240 of `main`'s 607 so far, addresses in `decomp/xbox.txt`; the last number is how alike they are, and those below .6 want checking) and
shows one. You supply `PD1.xbe`. What it told first: reading the place out of a matrix, setting a picture and entering a command to be sorted
are macros, with local pointers of their own; and `draw_0601D34A` has a local variable that nothing uses. What draws models differs there.

- A routine that calls a near neighbour with `jsr` instead of `bsr` is in another file: so `step_060117D4` isn't in the file of `draw_06011D48`.
- An array of two points is `short seen[2][2]`, handed over as `seen[0], seen[1]`: `draw_sight` went from 0.67 to 0.94 with that alone.
- `draw_060122F4`, the dragon that flies by itself, begins its constants with two that only the two routines before it use (`choose_0601226C`, `choose_060122BC`). So they are in one file,
  and what was `state.c` here is now the beginning of `rider.c`. That gave `draw_060129EA` its bytes.
- In it `models = table[n], mul_top(m);` is one statement with a comma: as two, `mul_top`'s address goes to r3 and not r2. Six pointers in a struct (`neck->b[i]`) and the same six as
  an array (`neck[1][i]`) aren't the same either: only the struct gives `mov.w =00c2,r4 / add r14,r4 / mov.w @r4,r4`. Its code is right to the last instruction; what differs is where
  three blocks of constants stand (the open question on constants in the middle of a statement, in saturn-shc's `docs/RULES.md`).
- `clip_06026BBC`, a line cut off at the five sides of the picture, is .94: 805 instructions, all on the stack. It gave two rules for routines that are too big to be optimised (sums of longs
  stay as they're written; the then-branch of an `if` loads again what its condition had), and the first of them gave `step_060A4E7E` of the fifth episode all its 1,627 instructions to the byte.
- `begin_06007880`, the dragon at the start of an episode, was one routine with the next in the disassembly: it ends in a `bra` to `step_06007FFE`, a call like any other to begin with.
  The three numbers of a turn are an array there (`head[3]`): each is `mov r14,r3 / add #122,r3`, where a named field would be `mov #122,r0`. Its C is right but for the order of some registers (.96), **yet it
  counts .32**: our C uses its variables 278 times, the compiler doesn't optimise a routine with more than 250, and the game's is optimised. `MDL_USES=300` shows the .96. That the limit is
  250 stands (`fly_0609BE68` has 252 and isn't optimised), so theirs was written with fewer uses. Tried and wrong: an inline routine for three numbers (214 uses, other code), a loop, a struct copied whole (a call).
- `invert_060204A0` works out the opposite of a matrix, leaves it on the stack, and nothing calls it.

## The other versions
- Preview for Japan (GS-9015, version 0.100, made on 6 January 1995): an earlier state of the same source, compiled for the Saturn; two rounds, no
  names in it. Of the 1,029 pieces of code found in its main program, 809 have the same instructions as one in the American release, 39 of those at a
  place that differs by 2 modulo 4. It is a second sample of what the compiler makes of the same C at another address. The weapons are an earlier,
  smaller edition: `make_target_data` and `shot_normal_disp` are as in the release, `DragonShot` has 306 instructions instead of 325.
- Preview for Japan (version 0.511, 31 January 1995), three rounds: 969 of the 1,053 pieces of its main program have the same instructions as one of the
  release, 161 of them new since the preview above. The weapons are on their way: `DragonRay2` is 0.95 like the release's, the others less.
- Sampler for America (version 0.901, 23 March 1995), three rounds: 1,046 of 1,059, and its rounds and title but for seven routines. What it lacks is
  mostly the hidden codes and what follows the end of the game.
- Some routines have the same instructions in another order in these, when they lie 2 bytes off a multiple of 4: `limit_06011330`, `in_sight_turned`,
  `step_06011A12`, `step_0601BCC8`. The two orders together narrow down what the compiler had before it put them in order.
- PC (Windows 95, 1996): optimised, no names. A program for each round, so it can tell which round a routine of the Xbox's is from:
  its R0 to R5 are ours, R6 is `round8`, R7 probably `round10`.
- PlayStation 2 (Sega Ages 2500): the rounds' code follows ours closely, with the same field offsets, and keeps 24 names (docs/NAMES.md).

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
