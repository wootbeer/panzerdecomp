# Panzer Dragoon (1995 Saturn) Decomp and Port

A decomp of Panzer Dragoon (Team Andromeda / Sega, Sega Saturn), with a native port to follow.

Unofficial, and not affiliated with the rights holders. **No game data is included.**
You need your own copy of the game.

## Status
| Step | |
|---|---|
| All 14 programs build back to the original, byte for byte, from assembly | done |
| The game's routines in C | 2,117 written, 15 to go, which are long: by instructions 92% is written |
| The C compiles to the same code as the game's | 1,542 of 2,117 (72%), 1,141 of them the same bytes too |
| Names | started: Sega's libraries by their real names, the hidden codes and the dragon's weapons; most others say what they do, and where they are |
| Port | after the matching C |

As of 2 January 2027:

| Program | Written in C | Same code | Same bytes | Still to write |
|---|--:|--:|--:|--:|
| The game's own engine (`main`) | 591 | 435 | 321 | 10 |
| Title and options | 20 | 16 | 14 | 0 |
| Episode 0, the hidden training course | 27 | 18 | 9 | 0 |
| Episode 1 | 240 | 186 | 125 | 0 |
| Episode 2 | 185 | 130 | 95 | 0 |
| Episode 3 | 320 | 243 | 183 | 0 |
| Episode 4 | 181 | 132 | 88 | 1 |
| Episode 5 | 182 | 100 | 59 | 0 |
| Episode 6 | 153 | 129 | 113 | 0 |
| Last episode | 118 | 83 | 73 | 0 |
| Demo 1 | 17 | 13 | 11 | 0 |
| Demo 5 | 38 | 34 | 30 | 0 |
| Demo 8 | 15 | 14 | 13 | 0 |
| Sega logo | 1 | 1 | 1 | 4 |
| The dragon's weapons, the same in 12 programs | 29 | 8 | 6 | 0 |
| **Together** | **2,117** | **1,542** | **1,141** | **15** |

*Same code* means the same instructions, constants and jumps as the game's; *same bytes* means that the constants between them are in the same places as well.
Still to write leaves out what stays as it is: Sega's libraries, and what was assembly to begin with. Few are left, but they are long: the two largest in `main` have
over 5,000 instructions each. See [docs/MATCHING.md](docs/MATCHING.md).

## Game Files
A disc image as `.chd`, `.bin` or `.iso`, in `gamefiles/`.

| Version | `1ST_READ.PRG` SHA-1 |
|---|---|
| USA (MK-81009, V1.001) | `977330b00f15af13e65f905f5cd8260ad62640bb` |

## More
- [BUILDING.md](BUILDING.md): how to build the decomp
- [docs/NAMES.md](docs/NAMES.md): what Sega called the episodes, enemies and options, and the hidden codes
- [docs/NOTES.md](docs/NOTES.md): how the game is put together
- [docs/MATCHING.md](docs/MATCHING.md): matching C

## License
The project's own code is GPL-3.0; see [COPYING](COPYING). The game itself remains the property of its rights holders.
