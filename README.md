# Panzer Dragoon (1995 Saturn) Decomp and Port

A decomp of Panzer Dragoon (Team Andromeda / Sega, Sega Saturn), with a native port to follow.

Unofficial, and not affiliated with the rights holders. **No game data is included.**
You need your own copy of the game.

## Status
| Step | |
|---|---|
| All 14 programs build back to the original, byte for byte, from assembly | done |
| Names | 235 of 2962 routines: Sega's libraries, by their real names, and the hidden codes |
| Matching C | started: 377 of the 514 routines written so far in `main` are the same, and the dragon's weapons (25 routines, the same file in 12 programs) are in C, 5 of them the same; in `src/`, see [docs/MATCHING.md](docs/MATCHING.md) |
| Port | after the matching C |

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
