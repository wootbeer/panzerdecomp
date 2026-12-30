# The game's own words

For naming routines, so that they are called what Sega called things. Sources, all on archive.org:
- US manual, 1995: `Panzer_Dragoon_1995_Sega_US`. Story, buttons, options, levels; no enemies.
- Sega's Japanese guidebook (公式ガイドブック): `panzerdragooncompleteguide`. Places and enemies; read from the pictures of its pages.
  The scan has no pages for the bosses, for episode 5's place or for the last episode. English is ours.
  In code they are written small, as in Bulk Slash: `fly_stinger`.
- The text in the programs.
- The PlayStation 2 version (Sega Ages 2500, `SLPM_627.18`): 24 routine names, the programmers' own. See below.
- The PC version's manual and help: Homing Laser, Radar, Energy Bar, Drive Mode, Shoot Mode, Sky Rider, Dark Dragon, Burrower.

## Episodes
| Program | Episode | Place |
|---|---|---|
| round0 | Episode 0 (hidden) | |
| round1 | 1 | 水没都市, sunken city |
| round2 | 2 | 砂漠, desert |
| round3 | 3 | 帝国軍発掘所, Imperial excavation site |
| round4 | 4 | 旧世紀遺跡, ruins of the Ancient Age |
| round5 | 5 | (not in the scan) |
| round8 | 6 | 帝国首都, Imperial capital |
| round10 | Last Episode | |

## Enemies
| Episode | Guide | Name to use |
|---|---|---|
| 1 | フライスティンガー | FlyStinger |
| 1 | 電気バチ | ElectricBee |
| 1, 2 | カンヘルドラゴン | KanheruDragon (spelling not known) |
| 1 | エクトディスカス, アメーバ | EctoDiscus, and the Amoeba it spits |
| 1 | 幼生ドラゴン | LarvaDragon |
| 1 | 食虫花, オスムシ | InsectFlower, and its decoy Osumushi |
| 2 | シームルグ | Simurgh |
| 2 | 寄生虫 | Parasite |
| 2 | ハチもどき | FalseBee |
| 2 | 砂虫 | SandBug |
| 2 | ワーム, 子ワーム | Worm, WormChild |
| 1 (its boss), 3, 5 | 大型戦艦 | LargeBattleship |
| 3, 4 | 夜間戦闘機ヤシャ | Yasha, night fighter |
| 3 | 砲台 | GunTurret |
| 3 | ハンタータイプ01, 02, 04, 05 | HunterType01, 02, 04, 05 |
| 4 | ガードロボット Aタイプ, Bタイプ | GuardRobotA, GuardRobotB |
| 4 | 攻性生物残骸 | BioWeaponRemains |
| 4 | 攻性生物遠距離戦闘タイプ (拡散レーザー) | LongRangeBioWeapon (spread laser) |
| 5 | 戦闘機ディーヴァ | Deva, fighter |
| 5 | 中型戦艦 | MediumBattleship |
| 5 | 戦闘機ガンダルヴァ | Gandharva, light fighter |
| 5 | 戦闘機ガルーダ | Garuda, fighter |
| 5 | 攻城要塞 | SiegeFortress |
| 1, 5 | 護衛機 | EscortFighter |
| 5 | 空母 | Carrier |
| 6 | ハンタータイプ03 | HunterType03 |
| 6 | アスラ | Asura, attack craft |
| 6 | 民間船 | CivilianShip (not counted in the shot down ratio) |
| 6 | 対地制圧用生物兵器 (クモ) | Spider |
| 6 | 量産型ドラゴン | MassProducedDragon |
| 6 | ポッド, ポッドスティンガー | Pod, PodStinger |
| 6 | 強襲艦 | AssaultShip |
| 6 | プロトタイプドラゴン | PrototypeDragon (the manual's Dark Dragon; can't be hurt here) |

The hero is カイル・フリューゲ, Kyle. `ROUND5.PRG` also names the parts of its boss, at `060B59B8`: BossAll, Boss0, Boss1, Pod_L,
Pod_R, Joint, Mech, Pod_b0, Pod_b1, Canon, TowAll, Tow_l, Tow_m, Tow_t.

`ROUND3.PRG` has its boss's at `060B7740`: Na_weak, A_weak1, A_weak2, A_body, A_hane1 to A_hane6 (*hane* is a wing), B_body1, Nb_weak, B_weak1, B_weak2,
B_joint, Nb_left, B_left1 to 3, Nb_right, B_right1 to 3, Nb_back, B_back1 to 3. `ROUND4.PRG` at `060B29C4`: boss, boss4_0, boss4_1, body_l_0 to 2,
neck_t_0, neck_t_1, hand_r_u_0 and 1, hand_r_l_0 and 1, hand_l_u_0 and 1, hand_l_l_0 and 1.

## Buttons and options (manual)
X, Y, Z: flight view STANDARD, DYNAMIC, LONG RANGE. A, B, C: fire, hold to lock on (up to eight). L, R: look around.
Options: UP/DOWN (NORMAL/REVERSE), CONTROLLER SETTING, VIEW CHANGE, SOUND MODE, SOUND BALANCE, MUSIC.
Levels: EASY (ends after Episode 4, endless continues), NORMAL (3 credits), HARD (0 credits).

## Hidden codes
All 14 of `hidden_codes`, entered on the title's menu. The buttons are from the game's table; their bits: 10 up, 20 down, 40 left,
80 right, 800 L, 8000 R, 4000 X, 2000 Y, 1000 Z. What they do is from the code and players' lists; none was tried in a running game.

| | Buttons | |
|---|---|---|
| 0 | up up down down left right left right X Y Z | Episode Select |
| 1 | L L R R up down left right | Invincible Mode |
| 2 | L R L R up down up down left right | Wizard Mode |
| 3 | up right down left, three times, then up | Rolling Mode |
| 4 | up up up down down down left right left right left right L R | Episode 0 |
| 5 | up up down up right right left right down down up down left left right left | the ending |
| 6 | up up down up left left right left down down up down right right left right | the hard level's ending |
| 7 | R L R L up left down right up | prints the text at `06084C10` (what it says: not looked at yet) |
| 8 | up X right Y down Z left Y up X | opens the extra weapons and Sega logos, and code 9 |
| 9 | left left right right up down up down L R | the dragon alone |
| 10 | up X right X down X left X up Y Z | the rider alone, console set to German |
| 11 | up Y right Y down Y left Y up Z X | the same, French |
| 12 | up Z right Z down Z left Z up X Y | the same, Spanish |
| 13 | up right down left up Z X Y up left down right up | the same, Italian |

## The programmers' own names
The PlayStation 2 version has no symbol table left, but the file of the dragon's weapons kept a debugging call at the start of
each routine, which passes the routine's name to a routine that does nothing. It is there eight times, once for each round,
with 24 names: `DragonShot`, `DragonRay`, `lockon_cancel`, `shot_lock_target`, `make_target_data`... The Saturn has the same file
in the same order in twelve of its programs, and the names are now on it there (`decomp/symbols.txt`, `[round1]`).

What they say of how Sega named things:
- What the player does is written `DragonShot`; its helpers `lockon_hit`, `shot_lock_disp`.
- `disp` draws, `_2` and `_3` are versions of the same thing, `mir` is a shot sent back (a mirror; our reading).
- `Shot` is the gun, `Ray` the homing laser.

It also prints `DragonInit` and `collisionInitForNext`; which Saturn routines those are is not known yet.

"Panzer Dragoon Flash" (three episodes, for Flash 6; its scores went to a server of sega.com, so it looks like a promotion of Sega's own) has no
names from the game: those in its scripts, such as `LifeMeter`, `enemieskilled` and `lock1bar`, are its own.
