# race2: 0x80078000-0x800A0000

445 functions start in this range, all named in `docs/names/race2.json`. The first is 80079F74: the bytes from 80078000 to there belong to `FontMgr_AddText` (80074B0C), which starts before the range.
Structs are in `docs/structs/race2.h`. Class names that start with C come from RTTI. All other class names and all file paths are descriptive, because no source paths survive in the program for this code.

## Files in address order

File limits come from call structure and class changes, not from debug data, so they can be off by a small function at either end.

| Range | Suggested file | Content |
|---|---|---|
| 80079F74-8007B51F | game/system/font_mgr.cpp | Four debug/menu fonts (11, 14, 18, 24), width calculation, clip ranges, text replace |
| 8007B520-8007BEB7 | game/card/card_info.cpp | `/Card/CardInfo.dat`: cards, monsters, magic, traps, shots, decks |
| 8007BEB8-8007D16F | game/graphics/anm_set.cpp | AnmSet: all six animation kinds of a resource on one model |
| 8007D170-8007E367 | game/graphics/anm.cpp | Anm: one animation of one kind |
| 8007E368-80084A63 | game/race/hud/race_card_hud.cpp | 6 hand cards, 3 set cards, notice card, scrolling card text |
| 80084A64-80084E53 | game/graphics/anm_blend.cpp | AnmBlend: several animations with weights |
| 80084E54-80087EA7 | game/race/hud/race_gauge_hud.cpp | 12 counters, charge bar, speed meter |
| 80087EA8-80089B8B | game/race/hud/race_life_hud.cpp | 4-digit life points that count up and down |
| 80089B8C-8008A8C7 | game/menu/title_task.cpp | TitleDisp, Title, TitleFiles, CTitleTask |
| 8008A8C8-8008C387 | game/menu/main_menu_task.cpp | MainMenuDisp, MainMenu, CMMenuTestTask |
| 8008C388-8008C7CB | game/race/hud/racer_status_hud.cpp | Wrapper: one class for up to 2 players (800FE744), one for 3 or more (801057A0) |
| 8008C7CC-80091E0B | game/race/hud/race_result_hud.cpp | Ranking, reward list, retry/next buttons |
| 80091E0C-80092E37 | game/race/race_game_task.cpp | CRaceGameTask, race setup from GameData |
| 80092E38-80096A4B | game/data/game_data.cpp | 5 save slots, race settings, unlocks, versus profiles |
| 80096A4C-800978DB | game/menu/strap_menu_task.cpp | Strap screen and save-space check |
| 800978DC-80098B3B | game/race/race_camera_behind.cpp | Follow camera |
| 80098B3C-80098F47 | game/race/race_camera_round.cpp | Camera moved around the racer with pad 0, looks like a debug camera |
| 80098F48-800991F3 | game/card/effect_list.cpp | `/Card/EffectList.dat` |
| 800991F4-80099447 | game/card/monster_info.cpp | `/Card/MonsterInfo.dat` |
| 80099448-8009A1B7 | game/race/monster_action.cpp | Plays one monster action: model, effects, sounds, hit frames |
| 8009A1B8-8009D15F | game/race/shot.cpp | 50 projectiles. The static init 8009CF54 closes the file, so this end is firm |
| 8009D160-8009D7FB | game/data/text_data.cpp | `/Text/TextDataUs.dat` |
| 8009D7FC-8009DCD3 | game/menu/menu_data.cpp | Shared menu background, title and help text, menu music |
| 8009DCD4-8009E44B | game/race/racer_effect.cpp | Effect pair used by the bike and by the racer |
| 8009E44C-8009E867 | game/story/script_bg.cpp | CScriptBg, CScriptBgSolid |
| 8009E868-8009F6A7 | game/story/script_chr.cpp | CScriptChr: move, face, highlight, appear, vanish |
| 8009F6A8-800A0000 and on | game/story/story_script.cpp | ScriptReader, StoryScript. The op interpreter 800A0160 follows |

## How the parts work

- **Tasks.** CTitleTask, CMMenuTestTask, CRaceGameTask and CStrapMenuTask share a base (constructor 80014EB0, destructor 80014F04, vtable pointer at +0x10). Slots: +08 destructor, +30 OnInit, +34 OnLoad, +44 OnUpdate, +68 OnDraw, +70 OnChildEnd.
- **Race HUD.** The container (80067744 to 80067FCC, before this range) calls Load, Reset, Start, Update and Draw on each HUD class.
- **Text ids.** `GetText(group, sub, id)`. A packed id is `group*1000000 + sub*10000 + id`. The file is three levels of 12-byte nodes (id, count, pointer).
- **Card text.** Card +0C is the name and +24 the description in a race. The other text ids are listed in [GAME_FACTS.md](../GAME_FACTS.md).
- **Shots.** `ShotRecord.moveType`: 0 and 5 follow the course or home on a racer, 1 is thrown and becomes an area on landing, 2 becomes an area on hit, 3 uses a box test, 4 uses a cone test. Turn-rate tables 802A6958 and 802A6970 are filled at start-up.
- **Save slot.** 0xA00 bytes. A versus profile is the 0x86C bytes from slot +4; its last word is a byte sum.
- **Story characters.** Highlight 2 plays `evc_on`, 1 plays `evc_off`. Appear plays `ev_Indin` forward and vanish plays it backward.

## Open questions

- GameData: 3498[8] is written with the number of the chosen ready-made deck, but one place uses it to pick the bike number per character.
- RacerStatusHud: which icon tables the two icon rows use.
- MonsterAction_SetCenter: vector +4C and float +58 may be a target or an offset.
- RacerEffect record: the 0x104 record of MonsterInfo is the likely type for all callers.
- EffectList third table (0x4C records, read through 8004A844): meaning unknown.
- 803B1F58 and 803B1F5C are only seen being cleared.
- 802541D8 and 802541F0, read in Shot_HomeAlongCourse: probably turn intervals per homing level, like 80254208.
- StoryScript array +88 (2 x 0x24, set up by 800A3124) has no class name.
