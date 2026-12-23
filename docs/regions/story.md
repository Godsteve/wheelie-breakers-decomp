# 0x800A0000-0x800C8000 (key: story)

508 functions, all named. Class names starting with `C` marked proven come from RTTI. Names of controllers, views and HUD parts are descriptive. File names are suggestions; the binary holds no source paths for this range.

## Map

| Range | Suggested file | What it does |
|---|---|---|
| 800A0160-800A2878 | story/StoryScript.cpp | Story script player: 26 opcodes through table 802692B0 |
| 800A287C-800A29F0 | story/CScriptObjBase.cpp | Base of script characters, backgrounds and the text window |
| 800A29F4-800A2A54 | story/ScriptData.cpp | 22 characters, 14 backgrounds, 14 `_sold` backgrounds |
| 800A2A58-800A3120 | story/ScriptResource.cpp | Async loading of script files |
| 800A3124-800A3904 | story/ScriptTextLine.cpp, CScriptTextWindow.cpp | Typed text lines and the message window |
| 800A3908-800A652C | race/RaceVoice.cpp | Rider voices (8 slots) and the announcer |
| 800A6530-800A98xx | menu/Profile*.cpp | Profile choice and profile list |
| 800A9930-800A9D48 | gfx/ModelGroup.cpp | Model list in one g3d group, used by bike and rider code |
| 800A9D4C-800AB69C | menu/MenuDialog.cpp | One-button and yes/no dialogs |
| 800AB6A0-800ABEB0 | menu/MenuBaseView.cpp | Title bar and scrolling help line |
| 800ABEB4-800AEBF8 | menu/Option*.cpp | Options controller, top page, sound page |
| 800AEBFC-800AF0B8 | ai/AICardData.cpp | Loads the AI card tables |
| 800AF0BC-800B2FE0 | ai/AIPriority.cpp | 10 condition tests, 5 comparisons, card scores |
| 800B2FE4-800B31E0 | menu/LayoutText.cpp | Splits layout names such as `font_18_C_a` |
| 800B31E4-800B6504 | menu/OptionView.cpp | Destiny Draw, data (never drawn), edit and DS link pages |
| 800B6508-800B66DC | race/TutorialData.cpp | /Tutorial/Tutorial.dat |
| 800B66E0-800B7F48 | menu/TuneUp*.cpp | Tune-up menu |
| 800B7F4C-800BB1C0 | menu/Story*.cpp, StorySelect*.cpp | Story menu and stage selection |
| 800BB1C4-800BC804 | race/RaceMonsterHud.cpp | Monster values and gauge over the monster |
| 800BC808-800BDE74 | menu/StoryInter*.cpp | Intermission menu |
| 800BDE78-800BE6CC | menu/CStoryScriptTask.cpp | Runs a script file, then starts the next task |
| 800BE6D0-800BF1B0 | menu/StoryTitle*.cpp | Stage title screen |
| 800BF1B4-800C03F8 | menu/TutorialMenu*.cpp | Tutorial menu |
| 800C03FC-800C1D54 | menu/Grandprix*.cpp | Grand Prix menu |
| 800C1D58-800C5BB0 | race/RaceNoticeHud.cpp | 14 animated HUD parts, one shows a time |
| 800C5BB4-800C5D18 | race/CRaceTutorialCtrl.cpp | Bike controller for the tutorial |
| 800C5D1C-800C7288 | race/RaceDeckHud.cpp | Two-digit counter and card anim |
| 800C728C-800C7CC0 | race/RaceStatusHud.cpp | 4 status icons |
| 800C7CC4-800C8000+ | menu/CardListView.cpp | Card list; continues past the range |

## Menu pattern

Every menu is three objects: a task (from CLwTask), a controller (input, cursor, sounds) and a view (models, anims, texts). CLwTask slots: 08 destructor, 30 Init, 34 Start, 44/48/4C Main, 68/6C Draw, 70 WaitChild.

## Script opcodes

00 load character, 01 load background, 02 fade out, 03 fade in, 04 slide in, 05 slide in pair, 06 slide out, 07 slide out all, 08 face, 09 play BGM, 0A stop BGM, 0B show background, 0C show solid background, 0D unused, 0E voice and wait, 0F queue sound with delay, 10 wait for A, 11 wait frames, 12 say, 13/14 text line 0/1, 15 appear, 16 appear pair, 17 disappear, 18 remove all, 19 cross-fade background.

There is no branch opcode. Win and lose scenes are separate files (path table 8026D2E0), chosen by CStoryScriptTask.

## Voices

`RaceVoice_Request(rider, kind, front)` returns a ticket. Kinds 1-15h; the sound id comes from 80254B60 (16 characters x 61 ids). Kinds 4, 5 and 6 look for a line made for the rider's current monster.

## Open questions

- Voice kinds 13h to 15h: no caller is known. The other kinds are in [GAME_FACTS.md](../GAME_FACTS.md).
- RaceMonsterHud: the gauge (monster +19C / +19E) is not proven.
- Five ModelGroup loops are named after the called address.
- StoryCtrl byte +1C, and the full layout of CardListView (ends after 800C8000).
