# race1: 0x80040000 - 0x80078000

The range starts inside the race manager and ends with the text drawing code. The first function that starts here is 80040CE0; the last one, 8007621C, runs past the end of the range to 80079F74. 514 functions, all named; 21 names are guesses. Names come from reading the machine code.

The game keeps C++ class names only for classes with virtual functions. Names with a leading `C` (`CRacePlayerCtrl`, `CRaceAICtrl`, `CRaceBikeCtrlBase`, `CRaceCameraBase`) are the original ones. All other class names and all file names are descriptive.

## Files

The boundaries follow the class changes, so they are suggestions, not proven splits.

| start | suggested file | what it does |
|---|---|---|
| 80040CE0 | game/race/race_manager.cpp (starts before the range) | `RaceManager`: race states, intro and result scenes, pause, fades, split screen, tutorial steps, HUD status bits |
| 800486BC | game/race/race_player_ctrl.cpp | `CRacePlayerCtrl`: pad to steering, throttle and card buttons; records and plays back input |
| 80048E7C | game/race/race_resource.cpp | `RaceResource`: loads all race files and hands them out |
| 8004D914 | game/race/race_ranking.cpp | `RaceRanking`: laps, order, finish rules of each game mode |
| 8004F0C4 | game/race/stage.cpp | `Stage`: course models, visible areas, draw points, action points, goal line, text parsers |
| 80054F0C | game/race/race_ai_ctrl.cpp | `CRaceAICtrl`: computer driver and its card play; base class at the end |
| 8005B2B0 | game/graphics/g3d_resource.cpp | `G3dResource`: thin wrapper of the NW4R `ResFile` getters |
| 8005B48C | game/system/sound_manager.cpp | `SoundManager`: 96 sound slots, engine, loop and area sounds |
| 80063A28 | game/race/bike_engine.cpp | `BikeEngine`: rpm, gears, torque |
| 800640A0 | game/race/bike_wheel.cpp | `BikeWheel`: suspension and tyre grip |
| 80065880 | game/race/debug_camera.cpp | `DebugCameraMove`, `DebugMenu` |
| 800669E8 | game/race/rigid_body.cpp | `RigidBody` |
| 800676A4 | game/race/race_hud.cpp | `RaceHud`: owns every HUD part and forwards calls |
| 800680E0 | game/race/stage_hit.cpp | `StageHit`, `HitGroup`, `HitNode`: ray test against the course (HIT file, box tree) |
| 8006937C | game/race/bike_collision.cpp | `BikeCollider`, `RaceCollision`: bike against course and bike against bike |
| 8006C3C0 | game/race/stage_path.cpp | `StagePathCurve` (course curves from `.pth`); `StagePath` itself is at 80070034 |
| 8006CA10 | game/race/replay_recorder.cpp | `ReplayRecorder`: 4 pads, 36000 frames each, plus the random seed |
| 8006CC08 | game/race/race_monster.cpp | `RaceMonster`: the summoned monster beside the bike |
| 80070034 | game/race/stage_path.cpp | `StagePath` |
| 80070180 | game/race/bike_param.cpp | `BikeParam`: parser for `BikeParam%02d.txt`, 102 keys |
| 80071B2C | game/race/race_camera_base.cpp | `CRaceCameraBase` |
| 800720BC | game/system/save_data.cpp | `SaveDataManager`: SaveData.dat and banner.bin in Wii memory |
| 80073814 | game/system/font_mgr.cpp (goes on after the range) | `FontMgr`: collects text lines and draws them at the end of the frame |

## How one race frame runs

1. `RaceManager_Update` (8003DF8C) calls the handler of the current state at +0xC8. State 6 is `RaceManager_UpdateRace`.
2. Each racer asks its controller for input: `CRacePlayerCtrl_Update` or `CRaceAICtrl_Update`.
3. The racer steps `BikeEngine`, `BikeWheel` and `RigidBody`, then adds its `BikeCollider` to `RaceCollision`.
4. `RaceCollision_Resolve` sorts the boxes, tests bikes against each other, tests points against the course and pushes them out.
5. `RaceRanking_Update` applies the rules of the mode, and `RaceHud_Update` shows the result.

## Useful facts

- Game mode, first word of the setup: 0 race, 1 survival, 2 tutorial, 3 time attack, 4 direct start.
- Player tuning levels run up to 20. Accel factor is 0.6 + 1.2 * level / 20; handling factor is 0.8 + 0.6 * level / 20.
- A draw point comes back after 300 frames.
- Monster states: 0 none, 1 load, 2 summon, 3 idle, 4 attack, 5 destroy asked, 6 destroy, 7 and 8 fade.
- BikeParam keys are misspelled in the game (`TuboType`, `TuroboSize`, `CollFricCoff`). Text files must keep these spellings.
- A line in a BikeParam file that starts with `//` is skipped.
- Save data is checked in 16 KB blocks; the banner is 0xF0A0 bytes.
- Text supports ruby (small reading text above a word) and Japanese line break rules.

## Open questions

- The tuning level at racer entry +0x26 of the setup has no known meaning.
- `SoundManager_SetHandleMode13` (80062620): the byte it sends to the sound library is 1 or 2; the effect is not known.
- HUD parts at `RaceHud` +0x74 to +0x84 and +0x90 belong to classes outside this range and are not named yet.
- `RaceManager_ApplyCardEffectToOthersA` and `B` differ only in the function they call on the other racers.
- 80047794 and 80051878 are small destructors that only the exception tables use; their classes are unknown.
- `SetPointVelocity` of `BikeCollider`: its exact use is not settled.
