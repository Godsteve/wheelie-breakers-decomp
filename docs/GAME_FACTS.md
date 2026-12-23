# What the running game showed

Structure fields, numbers and states read from memory while playing (2026-12-22, see [LIVE_TESTS.md](LIVE_TESTS.md)).
Most lines were seen in one test game only. Notes marked 'in the code' come from reading the program.

## Easily confused fields

- Card text record (0x2C per card): +08 name on the Card Details page (CCardInfoWindow), in lists and dialogs; +0C name in the small card box (CCardDetailPanel) and in a race; +10 name in a list row; +18 description on the Card Details page (CCardInfoWindow); +1C type line on the Card Details page (CCardInfoWindow); +20 type line in the small card box (CCardDetailPanel); +24 description in the small card box (CCardDetailPanel) and in a race. +14 has no visible effect. +28 is the price.
- Despite their names, CCardInfoWindow is the full page titled 'Card Details' and CCardDetailPanel is the small box in the shop and deck lists.
- Racer flags (+0x508): 2 finished, 0x400 retired. RacerStatusHud_SetResultLabel: -1 nothing, 0 RETIRE, 1 and 2 Finish.
- SceneLayer +6C is the light colour and +7C the ambient colour.
- Racer +39C (headingMtx) has the position and heading of the body. It is not the matrix of the frame before and not always level.
- Replay camera +A0 switches the automatic zoom.

## 80013260-80040000

- CLwTask mode 1 is the race pause and mode 2 the Wii Remote error, so the slots *Mode1 belong to the pause and *Mode2 to the error. State 7 is waiting for a child task.
- TaskManager_CallSlot6C and CLwGraphics_CalcLate do not run while the game is paused.
- CLwTask_OnPostUpdate (80015F38) is doubtful: menu tasks override that slot with their *_Draw functions.
- Effect flags: 0x10000 loop, 0x8000 stop emission, 0x4000 finished.
- Behind camera: +78 height, +7C distance, +84 pitch (radians), +BD turns fast. Back camera: +AC fovy. Replay camera: +80 frame, +84 box index, +A0 automatic zoom.
- Racer +588 gas cut, +58C speed limit (never applied), +590 slowdown timer. Racer flags: 0x1000 look back, 0x20000 driving backward, 0x400000 temporary AI, 0x40000 brake disabled.
- Racer +5BC/+5C0 retire state and timer: 1 = 1800 frames, 2 = 180 frames fading, 3 = gone. It is also started at the goal, so it is not only for giving up.
- Racer +520 is started when the racer destroys a monster or brings a racer to 0 LP (from the code) and counts frames. +5A4 counts frames since the last card use or attack.
- RacerDuel +12C is a life point bonus added to 4000 at the reset. +136 is the number of points needed for a destiny draw, normally 10, from table 8024E630 by race length and lap.
- RacerDuel +278 counts frames since the racer was last a target; under 300 it is not a ready target.
- Card effect ids seen with card texts and pictures: 6 and 7 cost change, 10/11 D-Gauge rate up/down, 14 no brakes, 21 monster cannot attack, 23 free attack, 26/27 ATK up/down, 30/31 top speed up/down, 33 loss of control, 36 black fog, 40 hand cannot be used, 44 negate spell, 45 invincible.
- Tire effect types: 0 none, 1 smoke, 2 sparks at the side, 3 sparks at the tyre.
- g3d_IsDerivedFrom (80025B2C) compares only with the G3dObj type, so it is really G3dObj::IsDerivedFrom.
- Pad_HasExtension also returns 1 for pads that are not connected (device state 253).
- File_GetStatus: 1 while loading, 0 when loaded. Flag 2 of the File constructors makes a separate entry found by request id.

## 80040000-80060000

- RaceManager+0xC8 state: 1 stage intro, 2 VS intro, 3 start camera, 4 wait for music, 5 countdown, 6 race, 7 pause, 8 finish, 9 result, 10 tutorial message, 11 tutorial step cleared, 14 fade out, 15 end. +0xCC next state: 15 leave, 16 race again, 17 replay.
- RaceManager+0x11C[8]: finish place of each racer (0 = first).
- RaceManager+0x2AC[8]: card number shown next to each racer. +0x14C and +0x16C: status bits collected per frame for the left list.
- RaceManager byte +0x115: debug switch that prints the visible areas, for example 'Area:2[ 3 4 15 1]'.
- Race setup byte +0x29: Destiny Draw allowed. With 0, RacerDuel_TryDestinyDraw stops before RacerDuel_SearchDeck. The Options menu has a matching Destiny Draw on/off entry; whether it sets this byte was not followed.
- BP Acquired page gives names to the racer duel fields added up in RaceManager_CalcBattlePoints (taken from the line order; only lap bonus was tested by value): +0x434 spells used, +0x438 traps activated, +0x43C attack damage dealt (bonus from 20000), +0x440 take downs. RaceRanking_GetLapBonus is the line 'Lap Time Standings Bonus'.
- RaceRanking flags: 0x100 retired, 0x200 finished, 0x400 decided without crossing the goal (survival winner).
- RaceRanking+0x54: course position, whole part = segment, fraction = way through it. A lap counts at 1.517, matching Stage+0x45C = 1.52.
- RaceRanking_AddRetired (8004DCEC) was never called; the retired list was still filled in survival, inside the update code.
- CRacePlayerCtrl+0x25: look back is blocked. +0xC: replay flag, with 1 the pad has no effect on the bike.
- CRaceAICtrl+0x20: auto drive, set after the goal. +0x21: temporary AI while a human summons. +0x4C, +0x58 and +0x64 follow the racer position and are refreshed by CRaceAICtrl_UpdateState. +0x15C: stuck counter.
- AI obstacle entry (0x68 bytes): +0x54 distance, +0x58 side; the list is sorted by side.
- Stage+0x28FC flags: 0x100 goal line visible; 0x400 lens flare off.
- Stage+0x2920 is a byte that enables the lens flare.
- Stage of the first course (Satellite): 27 segments summing to 3468.3 = +0x2900, goal distance +0x2908 = 70.5, 12 draw points, 9 action points.
- RaceResource+0x524[12]: index of the common race effects, filled from the names at 8024C900.
- RaceVoice+0x1E7: near goal, becomes 1 about 5 to 7 s before the goal and 0 after it.
- SoundManager: +0x788 effect volume and +0x78C music volume (Options menu), +0x794 all paused. Sound slot of 0x14 bytes: handle, +4 used, +5 paused, +8 volume, +0xC pitch, +0x10 category.

## 80060000-800A0000

- Monster card record (u32(CardInfo+0x10)+0x40*card, CardInfo = u32(0x803B1F40)): +4 kind (0 normal, 1 effect, 3 synchro, 4 tuner), +6 life, +8 ATK, +0xA DEF, +0xC level, +0xE monster type (0 Dragon), +0x10 attribute, +0x12 summon cost, +0x14 attack cost.
- RaceMonster_GetCardType (8006E9C0) never ran in the tests. It returns the +4 kind field, not the monster type at +0xE.
- Magic card record (u32(CardInfo+0x14), 0x20 each): +8 effect id, +0xA second effect id, +0xC value, +0xE second value, +0x18 frames, +0x1A condition, +0x1C condition value. Condition 6 = own monster is a Dragon, 7 = own monster is a Synchro.
- Effect ids in RacerDuel_ExecuteEffect: 22 summons from the hand, 25 sets the monster flag +0x1D8, 47 destroys the own field monster.
- RaceMonster +0x1DC is the state: 0 none, 3 idle, 5 destruction asked for, 6 being destroyed with a fade, 8 fading out.
- Save slot: +0x234 number of different cards owned (126 = all), +0x48 number of Duel Runners owned (16 = all).
- GameData (0x807C7EA0): +0x3204 mode is 2 in a versus race, 4 in a test ride and 5 in the menu before it. +0x3208 is 0 in a versus race and 3 in a test ride. +0x320C is the lap count (3) and is copied at the start of a race; writing it later has no effect.
- GameData_SetupTestRiding uses mode 4 with one racer. The screen then shows lap times like a time attack, but the pause menu calls it a test ride.
- Racer +0x560 is 1 exactly in the tunnel and switches the reverb (effect send 0.5 instead of 0.0) (field inTunnel).
- BikeEngine: +0x5C wheel rpm, +0x60 rpm, +0x64 torque, +0x68 gear, +0x6C reverse, +0x6D clutch.
- RigidBody: +0x18 position, +0x24 velocity, +0x30 force, +0x5C torque.
- Collision point +0x34 is an offset in metres, not a velocity. Contacts between bikes last 60 frames.
- ReplayRecorder: +0 random seed (new at every restart), +4 frame counter (0 at a restart). The end frame equals the race length (18106 in the recorded race).
- SoundManager: +0x798 loop sound count; +0x79C loop sounds of 0x1C bytes: +0 handle, +4 sound id, +8 and +0xC volume and pitch (both 1.0 in the test, order not checked), +0x10 position; +0xB28 area count of the first area set (2 on this course); +0xCF4 listener count; +0xCF8 range; +0xD04 listener positions.
- FontMgr +0x43A9C is the x where the last text ended and +0x43AA0 the y of its last line. No reader of +0x43A9C was found in the game code.
- RaceCardHud_SetCostInfo: its 'usable' parameter means 'is a tuner monster'.
- CRaceCameraBehind: +0x78 height, +0x7C distance, +0x80/+0x84 angles.
- RacerDuel +0x2E8 is the state of the notice for the card that hit the player; the queue of such cards is at +0x296.
- RacerStatusHud2P_SetFieldMonster (801045C8) stores the field monster and RacerStatusHud2P_SetResultLabel (801048D8) the finish plate.

## 800A0000-800B8000

- Story script reader: +0 file, +4 next byte, +8 data, +C header (size at +8), +10 offset; the ops start at 0xC. StoryScript_Update (800A0160) returns 0 when the script is over.
- Story script places: 0 right, 1 centre, 2 left. CScriptChr +3C: 1 right, 2 centre, 3 left. Op 15 (appear) hangs the game when no face was set with op 08 before it; the shipped scripts always set one.
- ScriptTextLine +10 is the text width (640 or 583), not a speed; +18 is the text pane, +4 to +7 the colour. The shipped ops always pass typing = 0.
- ScriptResource +F4 = /Menu/Story/story_pos.brres, +F8 = /Menu/Story/story_window.brres. Backgrounds with _sold in the name are the hologram (Solid Vision) versions.
- Guide-visible bytes: OptionSoundView +230, OptionEditView +254, OptionDestinyDrawView +164, OptionDsLinkView +144. MenuBaseView +AC: help bar visible.
- Option pages: 0 top, 1 sound, 2 edit profile, 3 Destiny Draw, 4 summoning camera, 5 DS link. Save slot: +910/+912/+914 volume of effects, music and voice (1-10), +916 Destiny Draw on, +917 summoning camera on, +9CC new flags of Character Design, +9D4 of Duel Runner Design.
- OptionDsLinkView: +80 message (0 press A, 1 waiting, 2 success), +138 link state (1 waiting, 2 sending, 3 sent, 4 stopping), +145 result.
- Save slot +2 = slot used, +988 = story progress: above 1 the main menu opens the story menu (CStoryTask) instead of the prologue. Main menu item number 5, which is not shown, opens the tutorial menu.
- ProfileSelectView +160 to +162: item enabled flags. ProfileSelectView_IsItemEnabled (800A6EFC) also selects the first unused save slot when item 0 is asked, so it is not a pure test.
- ProfileDataCtrl result: 0 loaded, 1 empty slot chosen, 2 cancelled, 3 deleted.
- MenuDialogOk: texts at +D0 button, +D4 message, +D8 second message; the +D8 line is never drawn. Empty functions seen running: MenuDialogOk_Update, MenuDialogYesNo_Update, MenuBaseView_Start, ProfileSelectView_Update, TuneUpView_Update, OptionTopView_Update, OptionSoundView_Update.
- RaceVoice request kinds with the caller seen running: 1 card drawn, 3 from Racer_Update (action point in the code), 4 monster summoned, 6 monster attack command, 7 card played, 8 magic activated, 9 trap activated, 10 rider loses life, 11 monster damaged, 13 monster destroyed, 14 from RacerDuel_OnAttackHit (in the code: rival's life reached 0), 16 hit by magic, 18 set card destroyed. Only read in the code: 2 Destiny Draw, 5 synchro summon, 12 own life 0. No caller was found for 19, 20 and 21.
- Meaning of the numbered functions: RaceVoice_PlayKind4 = summon, 5 = synchro summon, 6 = attack, 8 = magic, 9 = trap, A = damage (kinds 10 and 11).
- RaceVoice (92FA66C0 in the race state): +18 request kind per rider, +28 front flag, +30 handles, +98 up to 4 chained sound ids per rider, +1B8 announcer ids, +1CC announcer handle, +1D0/+1D4 prepared line and its flag, +1D6 announcer request, +1F0 front handle. The line prepared at race start is id 62h = STR_VOICE_MC_069_1.
- Sound ids 1Eh to 68h are STR_VOICE_MC_ lines of the announcer. Rider voices are STR_3D_REV_VOICE_xxx_nn. Character ids: 1 YOU, 2 JAK, 3 USO, 4 AKI, 5 LUA, 6 LUK, 7 BOM, 8 MKR, 9 TKS, 10 HIM, 11 JIL, 12 YEG, 13 SC1, 14 SC2, 15 ZOK; 0 = player without a voice.
- sAIConditionTests (8026B688) order: 0 FieldMonster, 1 Hand, 2 DCounter, 3 SetCards, 4 Lp, 5 Status, 6 Place, 7 True, 8 Lap, 9 Geometry. sAIComparators (8026B6B0): Eq, Ge, Le, Gt, Lt.
- AICardData (9288DCC0 in the race state): +54 condition file, +58 conditions (122 entries of 10 bytes), +68 forbidden tables, +C8 priority tables. AIPriority +1C racer, +20 duel, +24 riders in race order, +44 their count (8), +48 own place counted from 0.
- AIPriority_GetDiscardScore is asked for all 6 hand cards when a computer rider has a full hand near a draw point; a card is thrown away only when a score is above 0.
- Racer: +474 = 1 selects ModelGroup_BlendColor instead of SetColor, +5BC retire step, +5C0 retire timer (180 frames of fading), +5C8 = 1 sets the outline ids again. Stage +290C: bike colours, 3 bytes per surface. The player is racer 0; the list on the screen is in race order.
- Black outlines depend on the ids of ModelGroup_SetOutlineIds: ModelGroup_ClearOutlineIds removes the outline. ModelGroup_ResetMaterials undoes SetAlpha.
- Card record (size 2C): +2 type (0 monster, 1 magic, 2 trap). Card 12h is Creebon. RacerDuel +86 hand count, +88 hand cards, +CA set card count, +122 life points, +126 D counter, +244 field monster.
- Tutorial.dat: number of lessons at +6 (12), then per lesson a step count and a pointer that is filled in by TutorialData_Setup; steps are CC bytes. TutorialData_IsLoading returns 1 while the file is loading; the name is right.

## 800B8000-800D8000

- SaveSlot +988 is the number of story clears (now named storyProgress), +98A is the story stage. With both 0, Story Mode starts with the prologue.
- SaveSlot +98C stageClears[10], +878 money (BP; buying a 3000 BP card took 50000 to 47000), +884 cards on sale (one bit per card), +8A4 tutorials done bits, +9C0 new cups.
- SaveSlot +39A (halfword) is the Destiny Draw card id, FFFF = none; written by the Destiny Draw setting screen.
- SaveSlot +4C is the bit mask of owned Duel Runners (FFFFFFFF made more runners selectable); +9BC new ready-made decks, +9DC..+9EB new cards (one bit per card, cleared when the cursor reaches the card in the shop), +9F4 u8[10] new recipe flags. +9F4 has two names in the sources: isRecipeNew (800D77D8) and recipeNamed (800D9E58); isRecipeNew is right.
- RaceNoticeHud_SetState (800C50F0): 0 countdown 3-2-1; 2/3/4 GOAL in/out/off; 5 time is up; 7 VICTORY; 9 DEFEAT; 11 Direct Attack; 13 Destiny Draw; 15 Action Points; 17 RETIRE; 19 Wrong Way; 21 Ranking Penalty; 23 dark screen; 25 red screen; 27/28/29/30 time message in/stays 300 frames/out/off. The number after each notice switches it off.
- RaceMonsterHud_SetState (800BC2B4): 0 hidden, 1 plain, 2 Attack ON, 3 leave, 4 Attack ON x2, 5 leave. SetNumber: row 0 = ATK, row 1 = DEF; colour 0 blue, 1 red, 2 and 3 white. SetGauge takes 0..1.
- RaceDeckHud_SetState (800C6F88): 0/1 hide/show, 2/3 deck flash, 4/5 Full Hand warning, 6/7 large picture of the drawn card. RaceDeckHud_SetNumber shows the cards left in the deck (player +82 minus +84).
- CCardListPanel_SetSlotCard (800C9320) arguments: panel, row, card id, copies in deck, copies in trunk, flag1, flag2, flag3. flag1 = locked (row hidden; CCardListPanel_GetSlotLock returns it), flag3 = Sold Out over the row. flag2 alone showed no visible difference in one still picture; the NEW mark follows CCardShopList_IsNew.
- CCardThumb_SetSize (800D1B70): 0 and 1 small, 2 medium, 3 large; 4 is ignored.
- CCardThumb_SetFlag1E (800D1BC4) writes byte +1E; no reader of it was found, and only CDeckView_Draw calls it, with 0.
- CDwhellTuneView_PlayArrow (800CF014): 0 = lower arrow (next runner), 1 = upper arrow. SetStatusGauge (800CEA60): 0 Top Speed, 1 Acceleration, 2 Maneuverability, full scale 20.
- CDwhellTuneView_SetBike (800CEF5C): runner ids 0 = A, 1 = Yusei's D-Runner, 2 = Wheel of Fortune.
- CDekkiRecipeList +10 is the card cursor in the deck (GetCursorCard gave 1, 43, 50 for 0, 3, 8); focus 0 = recipe list, 1 = cards of the deck. List mode 0 shows 'No data found.' for free places, 1 shows 'Create new file' (used by Save Recipe).
- CDeckView +33C1 (isShort) = at least one card of the shown deck is not owned; +33B9 cursor place, +33BA card id at the cursor, +33C2 destiny card, +33B8 = 1 while the card cursor is shown.
- CCardSet: +33F4 source (0 deck, 1 trunk), +33F5 filter (0 all, 1 monster, 2 spell, 3 trap), entries of 12 bytes with deck copies at +8 and trunk copies at +C (counted from the start of the set with card id * 12). 'Stock' in the names is called Trunk on screen.
- CScrollList: +0 top item, +6 cursor row, +8 visible rows, +C number of items.
- CCardInfoWindow in the shop is closed with x only; b does not close it.
- StoryTitleView_MoveCursor (800BF1AC) only returns field +144, which the ctrl takes as its cursor; it does not change the cursor.
- The Update functions of StoryView, StorySelectView, StoryInterView, StoryTitleView, TutorialMenuView and GrandprixView are empty.

## 800D8000-80124C00

- Course ids: 0 Duel Stadium, 1 Pipeline, 2 City - Bay Area, 3 Facility, 4 Satellite, 5 City - Suburbs, 6 City - Midtown.
- Matchup settings: rule 0 Normal, 1 Survival; laps 3/5/7/9; music -1 when closed. gGameData (807C7EA0) +353C = number of players chosen in the Matchup menu (1-4).
- Race HUD rule +4: 0 story, 1 Grand Prix, 2 Grand Prix Survival, 3 matchup, 4 matchup Survival, 5 test ride.
- Save slot: +4C owned bikes, +89C open courses, +9B4 new courses.
- RaceTimeHud strings: +9C total, +BC fastest lap, +DC fastest total.
- RacerStatusHud2P: +1230 field monster card id, +1290 result label, +12F0/+1310 lights, +1590 used-card frame kind (10/11/12), +10EC/+10FC animations. Status icon kinds 24/25/26 = monster/magic/trap card used. Face 0 normal, 1 happy, 2 hurt.
- RaceManager +2AC (hudValue) = last used card id. Its setter RaceManager_SetHudCardNo and the wrapper RacerStatusHud_SetFieldMonster (8008C6A0) set it.
- RaceRankingHud: +2CC visible flag; the slotTime fields are Duel Runner names; commands 2-5 only set the flags +37C/+380.
- CRacePauseMenu: +208 pad; +D8 type: 0 pause (Back/Restart/Exit), 1 result (Replay/Race Again/Change Rules/Exit).
- CRaceCardMotion: +0 RaceResource, +4 record, +8/+C effects, +48 frame; 4 objects per racer. Duel +2F4 = magicActive.
- RaceCamera modes: 0 behind, 1 round, 2 replay boxes, 3 summon, 4 course, 5 intro flight, 6 back. CRaceCameraReplay: +78 mode, +7C type, +80 frame, +84 box, +A0 auto zoom flag. CRaceCameraSummon +4C fallback camera.
- CourseLightGlare is the lens flare (model from RaceResource_GetLensFlare). Stage +2918 object, +2920 enable byte, never set in the courses tested.
- CPadErrTask: +25[pad] watch, +29[pad] needs connect.
- MatchUpEntry player +20 state: 0 entry prompt, 5 Entry Complete, 6 data panel, 8 Ready. Selection array 802A7D30, flag 803B2040.
- OptionSummonCameraView +164 = show the button help line.
- DsLink: +0 state (2 connected, 4 event 3, 6 sent, 8 ended), +4 DS id, +320 data, +324 size.
- CYesNoWindow type: 0 Yes/No, 1 OK only. CSaveLoadTask mode 1 has no caller found.
- CGPInterMenu +14 result: 0 Tune-up Mode, 1 Start Race, 2 Exit Grand Prix Mode. CStoryNextMenu +14 result: 2 next stage (default), 1 goes to the main menu.
- GrandPrix index 0 is the Bronze Cup; with index 3 CGPClearTask goes to the Grand Slam Champion screen (CGPComplete) and then the credits.
- CGPClear, CGPOver, CGPComplete and the two CStoryClear GetCursor functions run only on direction keys, get the key as second argument and return a cursor that is always 0; they are stubs of CGPInterView_MoveCursor / CStoryNextView_OnKey.
- CStoryClear is the ending picture with Yusei, CStoryClearB the one with Jack; both lead to the credits (CEndingTask/CStaffRoll).
- The 'warning logo' screen is the text 'Extension controller is required. Please connect Nunchuk or a Classic Controller.', shown after the strap screen and before the KONAMI logo.
- COpening_ParseLine splits a 'key: value' line of the opening's movie text, removes blanks from the key and leading blanks from the value, and returns the start of the value; 1633 calls at boot.
- COpening_DrawPre places and updates the effects (sparks, flames) and sub models; the main models are drawn without it.
- CDwhellTuneMenu 'change' screen (procState 2) was never used. RaceHud_Init/Setup call the empty X_Reset functions, RaceHud_Reset (race restart) calls X_Start.
