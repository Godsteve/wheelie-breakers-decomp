# Region engine: 0x80013260-0x80040000

637 functions. Real names known from the binary: `LwGraphics.cpp` (panic string), `CLwGraphics` (string) and `CLwTask` (RTTI). All other file names below are suggestions, and so are the class names `Racer`, `RacerDuel`, `RaceManager`, `RaceCamera`, which have no vtable. Boundaries follow changes of class, static initialisers and constant pools; they were not checked against split data.

## Files

| Start | Suggested file | Content |
|---|---|---|
| 80013260 | game/system/main.cpp | `main` |
| 80013294 | game/system/memory.cpp | Two heaps (MEM1 id 1000, MEM2 id 2000), `operator new/delete` with a "use MEM2" argument. Freed blocks wait in a list until the end of the frame. |
| 80013E00 | game/system/mem_tree.cpp | Red-black tree of free blocks, best fit |
| 80014EB0 | game/system/lw_task.cpp | `CLwTask` and its manager, four priority lists |
| 800162CC | game/system/system.cpp | Start-up of all managers, main loop, reset/power/exit |
| 80016950 | LwGraphics.cpp | Video setup, frame rate 60/30/20, buffer swap |
| 80017330 | game/system/debug_font.cpp | Debug text queue, `/DebugFont/font.brfnt` |
| 800185AC | game/system/file.cpp | `File` handle, asynchronous DVD queue, archives |
| 80019F1C | game/system/pad.cpp | Wii Remote, Nunchuk, Classic; game data stored in the remote |
| 8001BD6C | game/system/scene_layer.cpp | One viewport with camera, lights and a g3d ScnRoot |
| 8001C808 | game/system/scene_manager.cpp | 28 layers, draw order, fades, screen capture |
| 8001DA70 | game/math/ (matrix, quaternion, bezier, vec3, random) | Angles in radians; Bezier length and nearest point; MT19937 |
| 8002213C | game/system/screen_filter.cpp | Outline filter, fills, captured screen |
| 80023060 | game/system/home_button.cpp | Home menu |
| 80023740 | game/system/effect.cpp | Wrapper of the bpc effect library |
| 800246C0 | game/system/model.cpp | Wrapper of g3d ScnMdl |
| 800254E8 | game/system/motion.cpp | Wrapper of g3d character animation |
| 80025B48 | game/race/racer.cpp | Racer: control, physics, lean, sounds, effects |
| 80031568 | game/race/race_camera.cpp | Chooses one of six cameras |
| 80032188 | game/race/racer_duel.cpp | Card game of one racer |
| 8003D064 | game/race/race_manager.cpp | Race set-up, state machine, results (continues after 80040000) |

## Frame

`System_MainLoop`: DVD status, pads, Home menu, task update (mode 0, or 1/2 when paused), task state changes, deletion, delayed frees, scene calculation, task draw, swap, scene draw, debug text.

## CLwTask states

States 9 and up from the request functions are applied at the end of the frame.

| State | Called slot | Next |
|---|---|---|
| 0 new | none | 1 |
| 1 | 30 OnInit | 2 |
| 2 | 34 OnLoadWait every frame | 3, after `FinishLoading` (0xB) |
| 3 | 38 OnStart | 6 |
| 4 | 3C OnSleep every frame | 5, after `Wake` (0xD) |
| 5 | 40 OnWake | 6 |
| 6 | 44, 48 or 4C by mode; draw slots 50-64 | 4 after `Sleep` (0xC) |
| 7, 8 | 70 OnEnd | requested with 0xF and 0x10 |
| 9 | killed | deleted |

RTTI names of the derived tasks can be read from word 0 of each vtable: CTitleTask, CRaceGameTask, COptionTask, CStoryTask and others.

## Cameras (RTTI)

RaceCamera fields 4 to 18: CRaceCameraBehind, Round, Replay, Summon, Course, Back. Controllers: CRacePlayerCtrl, CRaceAICtrl, CRaceTutorialCtrl.

## Card duel

- Start: 4000 life points (maximum 9999), deck of 25, hand of 6, three set traps. 1000 gauge points give one counter, maximum 12.
- A card effect is `(effect id, value, value kind, target)`. `RacerDuel_ExecuteEffect` handles ids 1-49, `RacerDuel_CheckCondition` ids 1-37, `RacerDuel_CalcEffectValue` kinds 1-12.
- Up to 20 effects run at once. `RacerDuel_RemoveEffect` undoes them.

Effect ids read from the code:

| Id | Effect |
|---|---|
| 1, 2 | Damage / raise the field monster |
| 3, 4 | Life down / up |
| 5 | Swap life points |
| 7 | Card cost change |
| 8, 9 | Counters up / down |
| 10, 11 | Gauge rate up / down |
| 12 | Boost |
| 13 | Slow down (value 3000) |
| 14 | Racer flag 0x40000: brake input ignored |
| 16 | Destroy set traps |
| 17, 18 | Take card 23 / card 10 from the deck |
| 19 | Draw or search |
| 20 | Return monster to deck |
| 21 | Barrier |
| 22 | Summon from hand |
| 26, 27 | Monster value 1A0 up / down |
| 28, 29 | Monster value 1A8 up / down |
| 30, 31 | Speed level up / down |
| 32, 33 | Handling level up / down |
| 34, 35 | Acceleration level up / down |
| 37, 38, 41 | Discard random cards (type 0, 1, any or 3) |
| 39 | Discard the whole hand |
| 42 | End all own effects |

Value kinds: 1 x monster value, 3 x counters, 4 % of life, 5 % of monster attack, 7 % of the event value, 9 and 12 the last value, 10 x counter difference, 11 x last count.

## Race states

`RaceManager` +C8, jump table 802680D0: 1 to 3 intro states, 4 wait for sounds and fade, 5 countdown (220 frames, sounds at 180, 120, 60 and 0), 6 race, 7 pause, 8 and later end of race. The full list is in [GAME_FACTS.md](../GAME_FACTS.md).

## Open questions

- Slots 6C and 74 of CLwTask, state 8.
- `ScreenFilter_DrawOutline`: outline is concluded from the alpha ids per material and the shifted alpha samples, not seen on screen.
- Racer fields 2E4, 57A-57F and the tyre force constants of `Racer_UpdatePhysics`.
- RacerDuel flags at +130 and effects 15, 24, 43, 48, 49: the bits are known, the in-game meaning is not.
- 12 functions are not named: empty functions, constant returns and two forwards to the player controller (8002A764, 8002BACC).
