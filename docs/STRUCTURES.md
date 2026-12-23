# Structures

Fields of the game's structures by area and class. All offsets are hexadecimal and count from the start of the object.
A name in brackets like (8002BF34) is a function that shows the field.

- Offsets and sizes come from the machine code. Names describe what a field is used for; where the meaning is only a guess the line says **uncertain**.
- Meanings seen in the running game (states, flags, numbers) are in [GAME_FACTS.md](GAME_FACTS.md) and are not repeated here.
- C declarations are in `include/wb` (`engine.h`, `race1.h`, `race2.h`, `story.h`, `menu.h`, `libs.h`, `sdk.h`). Some of them still use an older name or leave a field as `unkNN`; the notes here are newer.
- `[8]` after a name is the number of entries, "stride" the distance between two of them.

Contents:
[Memory, files, tasks](#memory-files-tasks) -
[Graphics, scene, text](#graphics-scene-text) -
[Racer and motorcycle](#racer-and-motorcycle) -
[Duel, cards, shots](#duel-cards-shots) -
[Race and course](#race-and-course) -
[Computer riders](#computer-riders) -
[Cameras](#cameras) -
[Sound](#sound) -
[Race display](#race-display) -
[Game data and save slot](#game-data-and-save-slot) -
[Story](#story) -
[Menus: main menu, options, profile](#menus-main-menu-options-profile) -
[Menus: cards, deck, tune-up](#menus-cards-deck-tune-up) -
[Menus: match-up, grand prix, opening](#menus-match-up-grand-prix-opening) -
[Libraries](#libraries)

## Memory, files, tasks

**MemHeap**: size 24. The 0xC bytes behind each heap are the registration of the global object, not part of the heap (80013CC0). The two C++ allocators at g_memHeaps +60 and +70 hold {functions, heap, heap id}.

**MemBlock**: starts with a tree link: left 0, right 4, parent 8, u8 color C (80014428).

**CLwTask**: state 0, priority 4, next 8, previous C, virtual table 10. The second argument of every task constructor is the priority (80014EB0).
Virtual slots: 08 destructor, 0C state, 10 request run, 14 and 18 request the two pause modes, 1C finish loading, 20 sleep, 24 wake, 28 kill, 2C is dead. The callbacks 30 to 70 return an `s32`, which the caller ignores (80015690, 80015F38).

**FileRequest**: 105 and 106 options, 110 hasBuffer, 118 option (800199EC, 80019D30).

**PadManager**: repeat delay f32 244, repeatWait[4] 248, repeatButtons[4] 258, f32 268 repeat pulse, pointer to the Home Button menu's controller data 274, one entry of 0x10 per pad {KPADStatus *, f32 x, f32 y, device type} (8001A08C). The meaning of 244 and 268 is **uncertain**.
**Pad**: stride 90, a whole KPADStatus of 0x84 bytes at C.

**ReplayRecorder**: see GAME_FACTS.

**DebugFont**: count 0, entries[512] 4 of 0x114 {x, y, z, scale, color, text[0x100]}, enabled 22804, writer 22808, font 2280C, file 22810, ready 22814, buffer 22818 (800175FC).

## Graphics, scene, text

**CLwGraphics**: first frame buffer 0, second 4, current 8 (80016EA8), u16 width 1E, u16 height 20 (80023628).

**SceneManager**: scene roots[9] 4, outlineEnabled 2C, outlineSkip 2D (8001C854).
**SceneLayer**: light direction 70, draw order F8, fade colour 109. Flag 10 blocks the rebuild of the draw list (8001C0DC).
**ScreenFilter**: 0 outline texture {u16 width, u16 height, data, s32 thickness, colour}, 4 capture texture {u16 width, u16 height, data, texture object, format}, 8 size of the capture buffer (80022140, 800222E8).
**CourseLightGlare**: model 0, view count 4, light position 8.

**EffectManager**: the files[] entries are {definition, textures, number of textures} (80023F48). The four particle pools take 0x4BD5C0 bytes together (80023C00).
**Effect**: matrices f32[4][4] 60, scale 220 (four floats).

**Anm**: maximum frame 20. **AnmBlend**: material colour 8, texture pattern C, texture matrix 10 (80084A64).
**LightAnmResult**: position 8, aim 14, colours 20 and 38.

**FontMgr**
- 0 and 4 are counts, chars[256] at 8 and a second array at 21C08, 0x21C bytes per character, x first (80074A4C).
- 43808 visible, 43809 ruby font ready, 43869 text[0x200], 43A69 current character[8], 43A71 current tag[0x20].
- Fonts: slots of {writer, font, file, buffer, ready}: 4380C main, 43844, 43858 and 43830 for the font kinds 1, 2 and 3; ruby (small text above a line) in 43820 to 4382C (8007621C).
- Width and height of each font as s32 pairs: 43AA4 main, 43AAC kind 3, 43AB4 kind 1, 43ABC kind 2, 43AC4 ruby. So 43AC8 is the height of the ruby font.
- 43A94 color, 43A98 line spacing, 43ACC x of the line, 43AD0 narrow letters (0.75).
- Clip areas: count 43AD4, start 43AD8, entries from 43ADC of 0x18 bytes {end line, first line, x, y, width, height} (8007B49C).
- In the print functions the floats are x, y, z (depth) and width of the text box. The integers are wrap at the edge, colour and font kind.

**TextData**: data 4, isReady 8, first sub-groups C, first texts 10, groups 14. The file holds the group count at 10, the groups at 14 and tables from 18 (8009D384).
Keys of a text (file, group, index) are numbers.

## Racer and motorcycle

**Racer**
- Files and models: 14 RaceMonster, 20 stage, 24 race manager, 2C racer number, 30 isHuman, 38 body models, 3C effect parts, 40 / 48 / 50 body model[2], effect model[2], resource[2], 58 and 60 animation sets, 68 the animation "Solid", 70 Anm *, 74 rider models, 78 resource[2], 80 rider model[2].
- Rider motion: 88 motions[2][6] (move, stop, left, right, remote, start), B8 blends[2], C0 Anm *[2], C8 all motions found[2], CC and D4 blend index of "remote" and "start", DC animation object[2] (8002626C, 80027974).
- Model nodes: E4 head, E8 wheels[2][3], 100 arms[2][3], 118 arm lengths, 130 arm angles, 148 fork positions[2], 160 fork directions[2] (8002F0E4).
- 18C matrix[5], one for each ray of 4F0. One reading is shadow, another wheel parts: **uncertain** (8002FF48, 8002BF34).
- Effects: 27C tyre effect type[3], 284 tyre effects[3], 290 tyre effect time[3], 29C exhaust effects[7].
- Monster place: 2B8 position (node MNS_POS), 2C4 follow offset (node EFF_CNT), 2D0 follow distance.
- 2D4 collision radius, 2D8 box size, 2E8 lean angle, 2EC current steering limit.
- 2F0 start position, 2FC start angle, 308 angle around y. All angles are radians (80027394).
- 300 rider id, 30C world matrix, 36C body matrix, 3CC a second matrix, 42C position, 438 velocity, 450 normal of the ground, 45C normal of the course under the bike.
- 468 airborne (1 when no wheel touches the ground), 46C frames in the air (the jump sound starts at 5), 470 kind of ground, 478 time step.
- Input: 47C accelerator, 480 brake, 484 steering, 490 steering angle.
- Forces for front and rear wheel: 494 drive torque[2], 49C brake force[2], 4A4 share of the load[2], 4AC share at rest[2], 4B4 spring load[2], 4BC tyre load[2], 4C4 total load (8002BF34).
- Parts: 4C8 model parameters, 4CC bike parameters, 4D0 RigidBody, 4D4 BikeEngine, 4D8 wheels[2], 4E0 tilt, 4E4 and 4E8 colliders.
- 4EC and 4F0 are lists of HitRay, three for the wheels and five for the ground. 500 wheel contact[2].
- 50C time after a fall, 510 turn direction, 51A boost count[3], 51D boost total.
- Sound handles: 544 skid, 548 boost, 54C jump, 550 fall, 554 tyre, 558 turn, 55C second tyre sound. 564 counts the frames since the last landing sound.
- 568 has a voice, 580 spinning, 584 spin timer, 5A8 finish state.
- 5B0 drift state (0 none, 1 right, 2 left, 3 and 4 ending), 5B4 drift angle, 5B8 drift frames (80031240). With 5B0 set the rear wheel shows its effect also without slip.
- 5C4 start delay, 5C8 delay is over (800299FC).
- When the racer is not human, the control object is a CRaceAICtrl.

**Model parameters** (Racer +4C8): 1E4 front length, 1EC greatest tilt, 1F0 rear length (80027394, 8002A418).

**BikeParam** (Racer +4CC): 0 greatest steering angle, 4 the same at top speed, 8 greatest lean (degrees), C centre of mass (y at 10 is its height), 18 mass, 1C inertia, 38 wheel type (2 = double rear wheel), 3A sound type, 40 exhaust type or number, 44 exhaust positions, A4 exhaust scale, 108 engine data, 164 and 1A0 wheel data, 1DC collider data, 1E8 box size (800274C8).
19C and 1D8 are both set by the key TireSlipDump. A4 is never read from the file, because the original compares the value and not the key with "TuroboSize" (800704D0); this looks like a mistake of the original.

**BikeEngine**: the engine data of 0x5C bytes is copied to the start: u32 gear count 8, gear ratio[20] C. 70 gear count again, 78 greatest rpm, 7C base value for the greatest rpm, 80 step per level (80063A28, 80063F18, 80063FEC).

**BikeWheel**: 0 radius, 4 point on the ground, C distance to the centre of mass along z, 20 and 24 limits of the stroke, 34 wheel base, 3C 1 / time step (800643B0), 40 turn angle, 44 turn speed, 60 up, 6C tyre force, 78 the same in local axes, 84 slip smoke (above 8: effect 3), 88 velocity, 94 slip of the frame before, 9C stroke, A4 load, B8 position, C4 forward, 138 steering, 13C on the ground, 13D the same in the frame before, 140 frames in the air, 14C drifting, 14D both wheels on the ground, 150 fall height, 154 side force, 160 limited slip, 164 greatest grip, 168 slip / limit (8002BF34, 800657EC).

**RigidBody**: 4 inertia (three floats), 10 time step, 3C rotation and 4C angular velocity (four floats each), 68 matrix, A8 greatest speed (80066FCC, 8002E9BC).

**HitRay** (0x48 bytes): 0 start, C end, 18 mask (-1 no ray), 1C owner id, 20 hit position, 2C hit normal, 38 hit fraction (1.0 no hit), 3C attribute (0x100 tunnel), 40 hit, 44 vertex that is tried first in the next frame (8005750C, 8006A084).

**BikeCollider**: 40C sum of the strength of all points, 414 sum of point position * strength, 4B0 to 4B8 not known, 4BC / 4C8 bounds of the frame before, 4D4 / 4E0 bounds (smallest, largest), 4EC bounds valid, 4ED points valid, 4F8 margin (scale), 500 push for a collider without a body, 50C flag and 510 turn rate for hits on the course, 51C flag and 520 turn rate for hits between bikes, 52C factor for hits between bikes (8006A4E4, 8006972C). 510 and 520 are not friction or bounce.

**Racer input**: CRacePlayerCtrl 1C blocks the card commands when it is not 0 (80048998), 24 brake was released (80048810). The base class has an s16 at 8 that the constructor clears.

## Duel, cards, shots

**CardRecord** (0x2C): 0 id, 2 kind, 4 index in the table of its kind, 6 rarity, 28 price.
**MonsterRecord** (0x40): 16 divisor of the attack for one shot, 18 kind of attack (4 = three shots side by side) (800337BC).
Effects of monsters: 26 trigger, 28 side of the trigger, 2A effect[2], 2E value[2], 32 second value[2], 36 target[2] (1 itself, 2 others, 3 all), 3A frames, 3C condition, 3E value of the condition (8006DC08).
**MagicRecord**: 2 delivery (0 direct, 1 as a shot), 6 target mode (8003C234). 4 icon. **TrapRecord**: 2 icon (8010E728).

**RacerDuel**
- 14 stage, 24 last Shot, 28 the Shot before, 30 effect position.
- C4 hand is full, C8 cards still to draw, EC cards still to set (8003BA70, 80033650).
- 234 frame counter, 23C change of the attack cost, 24A attack asked for, 250 flags, 256 active card, 258 counter gain (80038658, 8003C050).
- 260 serial number of the attack whose other shots are blocked (FFFFFFFF none), 286 hit (1 racer, 2 monster), 288 result for the monster (80033FF4).
- 290 silent, 2EA timer of the notice.
- 2EC model effect active, 2ED it is on the monster, 2F0 its angle. 2F4/2F5 and 2F6/2F7: the same two flags for the two magic effects. 2FC, 32C, 35C and 38C[2] matrices (8003AC90).
- 41C event data, a ShotDamage.
- 448 combo timer, 44C racer of the combo.
- Picture and speech: 450 state, 454 timer, 458 kind, 45C racer, 460 voice, 464 voice ticket; 468, 46C and 470 are the next request (kind, racer, voice) (8003B114, 8003B2F0).
- 474 number of drawn cards, 478 drawn cards[10].

**ShotDamage** (0xC): 0 s16 attack (attack of the monster / divisor), 2 s16 source, 4 s16 card, 6 s16 power, 8 u32 serial number, the same for all shots of one attack (800337BC, 8003C538).
**ShotRecord** (0x44): 4 type, 6 flags (bit 1 passes through), 8 lifetime, A life of the area, C hit frame of the area, E homing level, 10 loop sound, 14 fly speed (0 = stands still), 18 hit radius, 1C area radius, 20 half angle in radians, 24 distance, 28 model[2], 2C model scale[2], 34 effect[2], 38 effect scale[2], 40 power (8009C7A4, 8009B820).
**Shot** (0x140): B1 course direction (1 backward, 0 forward), C4 frames until the next search for a target, CC half size of the box, E4 hit radius, 104 stage, 108 race manager, 122 hit of the box (-1 none), also used as a countdown (8009A930). The other fields are in `include/wb/race2.h`.

**RaceMonster**: 28 RacerDuel, 2C Racer, AC node ids of the effect places[26], 124 place of the summoning, 13C effect scale, 140 world matrix, 170 position, 17C speed, 18C card id, 198 effect id, 19C defense, 1A4 attack, 1B0 last damage, 1C4 and 1C5 flags cleared at load (8003AC90, 8006F0EC).
**MonsterInfo**: number of actions s16 at 6, number of racer effects at 8. An action is 0x114 bytes, a racer effect 0x104 (800993A0).
**Monster action record**: 4 last frame, 6 hit frames[10], 1A cancel frame, 1C sound[6], 28 sound frames[6][10], A0 effect[2], A4 bone[2] (1 to 25), A8 effect start[2][10], D0 effect offset[2], E8 effect scale[2], F0 model, F2 model bone, F4 model start, 104 model scale, 110 flags (bit 1: repeats) (80099B54, 80099818).
**Monster action**: 4 record, 8 effect[2], 10 model, 14 animation set, 18 matrix, 48 frame, 5C effect is on[2], 60 sound handles[6].
**Racer effect record**: 2 last frame, 4 sound, 6 sound frame, 8 effect[2], 10 effect start[2], 14 offset[2], 2C scale[2] in tenths, 38 model start (8009E150, 8009DF54).

**CRaceCardMotion**: 14 animation set, 18 matrix, 5C effect is on[2], 60 sound handles[4], 70 sounds are playing, 74 model scale, 78 drawn (800E1CC0). Its record: 2 last frame, A0 type (25 = follows the monster), CC effect position[2], E4 effect scale[2], F0 model start, 100 model scale.

## Race and course

**RaceManager**: 28 stage, 2C ranking, 48 voice, 50 display (RaceHud), 60 intro model, 70 camera position, 7C camera target, 8C start camera resource, 90 s32 length of the start camera, 94 matrix, D4 intro step, DC number of racers, E4 timer, E8 finish timer, 108 skip effects once, 10C flags, 13C alarm timer (21 on a new best lap), 2DC fade alpha, 30C time is up, 310 its timer, 400 hide display, 401 display is hidden, 410 update every second frame, 411 which half, 418 sound on (800417EC, 80044D28, 80041358).

**RaceSetup**: 0 game mode, 10 number of racers, 18 music, 1C tutorial lesson, 20 race kind (0 story, 1 grand prix, 2 versus, 4), 24 number of the race inside its kind, 2A second option beside 29.
Racers from 2C, stride 34: 0 bike, 4 character (0 = own profile), 8 suit, C helmet, 10 start place, 14 pad, 18 deck, 1C is a computer rider, 20 bike values[5], 2C name, 30 bike name (800926AC).

**RaceResource** (0x7C8)
- 4 bike models[2][8], 44 their textures, 84 rider models[2][8], C4 their textures, 2AC monster models[2][32], 3AC their textures (8004A850).
- 518 effect files (three per effect), 520 number of effects, 548 monster information.
- 724 load monsters, 725 load the display, 726 load common files, 727 use the debug files.
- 72C game mode (2 tutorial, 3 lap times), 730 race kind, 734 course, 73C number of players, 780 bike colour[8], 7A0 rider colour[8].

**RaceRanking**: 1FC start time of the lap, 220 finished (8004E920).

**Stage**
- 204 action point resource. Model arrays with 30 entries: draw points 24, 9C, 114, 18C; action points 208, 280, 2F8, 370.
- 3F4 goal model, 3F8 its matrix, 42C hit data, 430 hit group, 434 path, 438 path of the computer riders, 43C and 440 left and right edge, both StagePath * (8009B820).
- 444 and 450 goal posts, 45C course position of the goal, 460 reversed.
- 464 number of draw points, 468 positions[30], 5D0 matrices[30], B70 taken[30], BAC timer[30].
- BE8 number of action points, BEC positions[20], CDC matrices[20], 109C taken[20], 10C4 timer[20].
- 10EC and 17F4 lists of visible areas, s16[30][30], end mark -1 (800524C8). 1EFC areas[30] of 0x34, 2514 visible[30], 2532 has a light colour, 2533 colour.
- 2600 sound areas[10] of 0x4C (first word not 0 = used), 28F8 course number, 2904 lengths of the segments, 291C number of views (8005750C, 80054B68).

**BezierCurve** (0x30): four control points. `Bezier_FindNearestPoint` ignores y and returns -0.000001 or 1.000001 when an end is nearest. The point it hands back belongs to the last root, not the nearest one; this looks like a mistake of the original (8001FCC4).
Racer_UpdatePhysics averages the side force over 30 frames in three static variables and does not use the result (8002BF34).

**CRaceGameTask**: 14 race, 18 resource, 1C state (0 loading, 1 race, 2 result), 20 setup, 24 result (80091F74). **RaceManager** +104 is the same result.

## Computer riders

**CRaceAICtrl**
- 2C collision radius of the own bike, 30 height tolerance, 38 steering parts[3]: line, draw point, avoid (8005750C).
- 70 far point, 7C near point, 88 nearest point on the line, B8 direction to the far point, C4 direction of the line there, D0 and DC the same for the near point, E8 direction of the line at the bike (80055E80).
- F8 segment length, FC place in the segment, 100 the same as a fraction, 124 / 128 far time and fraction, 12C / 130 near time and fraction.
- 134 time to the draw point, 13C delay, 148 attack backwards, 149 had a monster, 158 time stuck, 164 racers by place[8], 184 place.
- 188 f32 frames since the last card, 18C card was used, 1AC f32 wait before the next card (8005A0F0).

**AI obstacle** (0x68): 0 position, C movement, 18 point of the hit, 24 left, 30 right, 3C far left, 48 far right, 60 radius, 64 is the first. The loop that works out the hit times uses the radius of the last obstacle for all of them; this looks like a mistake of the original (8005750C).

**AIDifficulty** (0x520): records[8] of 0x9C bytes, 4E0 level[8], 500 record index[8]. A record: 0 speed level[2], 4 bike level[3], C phases[3] of 0x30 {start, end, greatest speed[4], levels[4] of {speed, acceleration, handling}} (8011F580, 8011FC44).

**AI condition**: 3 kind, 4 index of the comparison (or card id or level for the hand kinds 4 to 8), 6 value (800B0194). **AI targets**: racers, count, needed; with needed below 0 the own duel is tested first and then no target may pass.
**AIPriority_IsInArea** reads half an opening angle at 20 and a distance at 24 of its first argument. Which object that is: **uncertain** (800AF808).

## Cameras

**CRaceCameraBase**: C position, 18 target, 24 up, 30 angle of view, 34 roll, 38 use the roll, 3C and 40 start at -1 (80071BD8).
**RaceCamera**: 1C mode, 24 look back, 30 direction of the movement (not up), 40 course position (80031988).
**Behind camera**: B8 s32 (800978DC). **Round camera**: 78 distance, 7C angle y, 80 angle x, 84 offset (80098C20).
**Back camera**: 48 eye offset[2], 60 target offset[2], 78 eye speed, 84 target speed, 90 eye seen from the racer, 9C target seen from the racer, A8 reset, B0 last eye, BC index of the offset (80124718).
**Course camera**: 48 course position, 4C movement, 58 direction, 64 speed, 68 rise, 6C target seen from the eye.
**Replay camera**: 8C number of boxes, 90 boxes, 94 resource, 98 model. A box (0x4C): 0 position, C smallest, 18 largest, 24 rotation, 30 camera positions[2], 48 mode.
**Summon camera**: 48 resource, 50 frame, 54 type.

## Sound

**SoundManager** (0xF24)
- 0 slots[96] of 0x14, 780 group (FF none), 781 system ready, 782 group ready, 784 volume of the categories[4], 795 stop the same voice first.
- 79C loop sounds: 32 entries.
- B1C area sets[2], stride 90: {sound handle, u8 active, f32 frames inside the area, s32 count, areas[32]} (8005BB0C, 80063878, 8006365C).
- C3C number of listeners for the sound areas, C40 these listeners[4] {u8 used, position}, C80 voices per listener.
- C84 streams[4] of 0x1C: 0 handle, 4 sound id, 8 is 3D, C position, 18 s8 priority, 19 is a voice (8005FD54).
- CF8 and CFC hearing range (normal, voice), D00 distance of the listener, D04 listeners[4] of 0x28 {position, direction, up, f32} (8005E520).
- DA4 engine listeners[4] of 0x10 {flag, active, position}, DE4 engine sounds[8] of 0x28: 0 used, 4 handle, 8 sound id, C next sound id, 10 volume, 14 pitch, 18 effect send, 1C position (8005BF6C).
- Slot +10 is the class of the sound id. Handles are compared with -1 and are numbers.

**RaceVoice**: 1E7 also blocks the normal navigation requests, 1E8 u8 (800A3F5C, 800417EC). `RaceVoice_Request(self, s32 rider, s16 kind, u8 front)` returns an s32.

## Race display

**RaceHud**: 4 card displays[], 14 life displays[], 24 gauges[], 78 ranking, 88 racer status, 8C map, 98 cut-in pictures (8003B114, 8003A43C).
Layout kind of most displays: 0 one player, 1 two players, 2 three or four players.

**RaceCardHud** (0x834): 74, 78 resources, 7C hand models[6], 94 set card models[3], A0 notice model[1], 118 hand animations[6][25], 370 set animations[3][7], 3C4 notice animations[5], 3D8 [3][2], 3F0 [3][2], 408 [3], 414 [6][2], 444 [3][2], 45C hand blends[6], 474 layout kind, 47C hand state[6], 494 set state[3], 4A0 notice state[1], 51C overlay of the set cards is on[3], 528 hand positions[6], 570 their base positions, 5B8 set positions[3], 5DC notice position[1], 5E8 scale, 5F4 movement per frame, 608 left, 60C right, 614 how far the text is too long, 618 text scroll, 61C end of the scroll, 828 / 82C / 830 text groups, 82C for the name in the notice (8007EB48, 80082268, 8008206C).

**RaceGaugeHud** (0x2A4): 0 base data, 4 counter data[12], 38 resource, 44 counter models[12], 94 counter animations[12][2] (on, off), 10C layout kind (the counters exist only for one player), 11C counter state[12] (2 = switching off), 208 counter rotations[12] in radians, 298 scale (8008522C, 80087A5C).

**RaceLifeHud**: 48 digit animations, used as a flat list with 7 per digit. One access uses i * 8 + 3, which is animation 3 + i of digit i: each digit has its own one. C4 state, 0 to 4 (80089570).

**RaceResultHud** (0x9B8): 0 title data, C button data[4], 1C row data[2][8], 5C resource, 60 title models[3], 6C row models[2][8], B8 button models[4], CC row animations[2][8][8], 2CC animation[1], 2D0 button animations[4][6], 330 row blends[2][8], 370 rows[8], 780 mode (0 story, 1 grand prix, 2 replay or lap times, 3 others), 798 title position, 7A4 row positions[8], 81C button positions[4], 84C scale, 864 names[16], 8C4 reward title, 8C8 reward labels[9], 8EC unit, 8F0 reward texts[9] of 0x10, 980 row texts[8] (8008CD8C).
A row (0x80): 0 used, 1 step (0 in, 1 waiting, 2 out), 5 plate, 78 text, 7C name.

**RacerStatusHud2P**: every list has eight racers. 0 face textures[8], 20 life textures[32], 120 card textures[8][3], 180 card textures[8][6], 260 resources[3], 26C face models[8], 28C rank models[8], 32C set card models[24], 38C hand card models[48], 44C models[8], 484 face animations[8][10], 118C active, 1190 icon visible[8], 11D0 base face[8], 1230 / 1250 / 1270 rank or field monster, set cards, hand cards[8] (first one: see GAME_FACTS), 15B0 face positions, 1610 life positions, 1790 set card positions, 18B0 hand card positions, 1AF0 status positions, 1B50 and 1C70 card positions, 1EB0 scale (800FF50C, 801035C4).

**RacerStatusHud4P** (0xE4): 0 resource, 4 panel models[4], 14 rank models[4], 24 frame model, 28 panel animations[4], 38 rank animations[4], 48 visible[4], 58 panel is on[4], 68 number of racers, 6C panel positions[4], 9C rank positions[4], CC frame position, D8 scale (80105924).

**RaceMapHud**: 34 map models[7], 50 number models[4][2], 70 road models[4], AC number animations[4][2], CC loaded or visible (**uncertain**), D0 visible or ready (**uncertain**), D4 map index, D8 rotation, DC map scale, E0 map offset, EC characters[4], FC upper limit of the character number, 100 icons[8], 120 icon positions[8], 180 position, 18C number positions[4][2], 1EC road positions[4], 24C scale (800E3674, 800E3D98).

**RaceRankingHud**: 0 row texts[2][8], 4C models[2][8], 8C animations[2][8][8], 2D4 slot used[8], 2F4 slot state[8], 314 slot style[8], 388 frame position, 394 base position, 3A0 slot positions[8], 400 scale, 40C slot names[8], 42C second line[8], 44C racer names[16], 48C their second line[16], 4CC / 4D0 / 4D4 text groups (800E5680, 800E62CC).

**RaceTimeHud**: 0 model file, 4 resource, 8 model, C animations[2], 14 loaded, 18 visible, 1C fade state, 20 lap colour[3], 2C total colour, 30 centre, 34 fade frame, 38 fade colour, 3C lap texts[3][0x20], FC texts[9], 110 lap labels[3], 120 scale, 12C text groups (800FBD58).
**RaceTitleHud**: 1C scale, 28 course name, 2C rule, 30 race name, 34 text groups.
**RaceClearedHud**: 0 loaded, 4 state, 8 model, C timer, 10 text, 14 text group (8010853C).
**RaceCutinHud**: 10 announcer model, 24 character models[2], 3C character animations[10], 68 loaded, 6C announcer state, 70 character state[2], 78 announcer position, 84 character position, 90 scale (80121964).

**RaceNoticeHud**: 0 notice data, 4 digit data[6], 1C resource, 20 card resource, 24 notice models[13], 58 message models[2], 60 digit models[6], 78 start animations[2], 80 goal animations[4], 90 notice animations[11], BC message animations[2][2], CC digit animations[6][3], 114 screen kind, 118 visible, 11C show line[11], 148 show count[2], 150 show result, 158 line position, 164 count position, 170 message positions[2], 188 digit positions[6], 1D0 scale (800C2328).
**RaceDeckHud**: 14 frame model, 18 deck model, 1C drawn card model, 20 digit models[2], 28 warning model, 2C deck animation, 30 drawn card animation, 34 digit animations[2], 3C warning animations[3], 48 screen kind (0 whole, 1 half, 2 quarter), 50 visible, 54 / 58 / 5C states, 60 position, 6C digit positions[2], 84 scale (800C5F54).
**RaceMonsterHud**: 0 gauge data, 4 frame data, 8 digit data[2][4], 28 and 2C resources, 30 frame model, 34 gauge model, 38 digit models[2][4], 58 frame animations[4], 68 gauge animation, 6C digit animations[2][4] {figure, colour}, AC loaded, B0 visible, B4 frame position, C0 digit positions[2][4], 120 offset, 12C scale, 138 gauge (800BB454).
**RaceStatusHud**: 0 resource, 4 models[4], 14 animations[4], 24 visible, 28 icon state[4], 38 position, 44 scale (800C7380).

**CRacePauseMenu**: 0 file data[5], 14 button data[4], 24 resource, 28 base models[2], 38 and 48 help models[2] (Nunchuk, Classic Controller: **uncertain**), 50 info model, 54 title model, 58 note model, 5C button models[4], 6C info animation, 70 button animations[4][6], D0 pause type, D4 result type, DC visible, E0 state, E4 cursor, E8 number of buttons, EC and F0 number of buttons for pause and result, F4 result, F8 base, 104 help, 110 info, 11C title, 128 note and 134 button[4] positions, 164 scale, 170 title text, 174 info texts[4], 184 button texts[4], 1A4 texts for pause and 1C8 for the result (title, four info texts, four button texts each), 1EC to 204 text groups (800E85EC).

## Game data and save slot

**GameData**
- 0 save slots[5] of 0xA00, 3200 active slot, 3210 number of racers, 3214 number of players.
- Racers of the next race, eight entries each: 3218 character, 3228 bike, 3238 helmet, 3248 suit, 3258 deck of 0x3A bytes, 3428 bike values[5], 3478 start place, 3498 number of the chosen ready-made deck, 34B8 pad, 34D8 name, 34F8 bike name (80094288).
- 34A8 course, 34AC music, 34B0 game mode, 34B4 race index, 3518 result places[8], 3538 grand prix, 3540 menu cursors[4], 3550 course of the test ride, 3554 number of unlocked things, 3558 their list.
- 35D4 profiles[4] of 0x86C (as in the save slot from +4), 5784 profile valid[4], 5788 decks brought by a player, stride 7A, 5970 bits per player for the other colour (800940E8), 5980 profiles of the Wii Remotes.
- 7B30 loading task, 7B35 something changed and must be saved, 7B36 player, 7B37 can skip, 7B38 main pad, 7B40 clock (one 64-bit value), 7D48 won DP (800950BC, 80096530).

**Save slot** (0xA00)
- 0 id, 4 name, 24 bike name, 44 chosen bike, 50 number of card slots of the bike, 52 cards on the bike[5], 5C the same for each bike[16][5], FC bike values[5], 108 owned copies of each card (s16 per card) (8009669C).
- 364 current deck, 3A0 ready-made decks owned (18 bits), 3A4 costume, 3A6 Duel Runner design, 3A8 saved recipes, stride 7A.
- 86C checksum: sum of the 0x868 bytes from +4 (800964CC), 870 option, 874 play time in seconds, 87C times the story was finished (up to 999), 880 progress flags, 8A0 open characters, 8A8 best total time per course.
- 918 progress per cup[4], 920 cup points[4][8], 960 place in each race[4][5] (0 = won) (800950BC).
- 9A8 time of saving (one 64-bit value), 9B0 and 9B2 counters of the character and Duel Runner design (**uncertain**), 9B8 new bikes, 9C4 new characters, 9C8 new music (bits 1, 2, 4).
- The number at 98A is a story stage, not a rank.

**Deck** (0x3A): 0 id, 2 cards[25], 34 number of cards, 36 Destiny Draw card, 38 not known. **Deck recipe** (0x7A): name[0x40], then a deck (800DA350, 80094AF4).
**Unlock texts** (80251E18): [2][17] of {not known, text ids[30]} (80096134).

## Story

**StoryScript**: 20 kinds of commands in a table of 12-byte member function pointers; entry 13 is filled at the start (800A2854). A command: 0 op, 2 argument or id, 4 / 8 / C s32 arguments. The backgrounds and characters are lists of CScriptObjBase *. The work area holds step, count and data of the running command: alpha or frame count first, then the current frame (800A0468, 800A25DC).
**CScriptObjBase**: virtual 08 init, 10 draw. **CScriptTextWindow**: size 30.
**CScriptChr**: 1C distance of the movement, 28 start position (8009F538).
**StoryScript_Setup** reads five nodes: background place, right, centre and left place, start place of the background (8009FD84).
**Tutorial data**: 0 file, 4 header (count at 6), 8 lessons {number of steps, steps} (800B661C).

## Menus: main menu, options, profile

**Menu tasks**: CLwTask, then 14 child, 18 state, 1C menu, 20 menu data, 24 music handle or a flag of the task (800F2D6C, 8008A4F4).
**Menu object**: 0 menu data, 4 view, 8 dialog, C state, 10 not known, 14 result, 18 and 19 flags, 1C title, 20 visible, 21 decided or opened from the story (8011B8CC, 80114E9C).
Different layouts: StoryCtrl {0 menu data, 4 loader, 8 view, C state, 10 cursor, 18 title, 1C deciding}; ProfileSelectCtrl {4 view, 8 state, 10 cursor, 18 title}; CGPOverMenu {8 state, C cursor, 10 result, 18 title, 1C visible, 20 layout type}.

**MenuBaseView**: B0 title, B4 help text, BC visible, BD scrolling, C0 text x, C4 right end of the text, C8 wait (800AB6A0).
**MainMenu**: 0 menu data, 4 display, 8 state, C cursor, 14 texts[7], 30 decided. Its display: 0 button models, 28 animations (six per button), 1B8 button states (8008BA50, 8008B59C).
**TitleDisp**: 0 model[1], 4 position model[1], 8 resource, C position, 18 animations[2] (80089C5C).
**MenuDialogOk**: 18 animations (six per button), 60 button state, 64 cursor, 68 visible, 6C ready, E0 message (800AA478).
**MenuDialogYesNo**: 20 animations (six per button), 54 positions[4], 8C button state[2], 94 cursor, 98 ready, 9C text positions[4], CC text sizes[4], FC fonts[4], 10C alignment[4], 11C texts[4], 12C button guide, 130 wide-screen scale (800AAFD0).
**CYesNoWindow**: 0 parts[3] {model, position}, 18 buttons[2], 38 text groups, A8 resource, AC scale, B8 and BC button guides (800E78D0).

Views share one order: models, positions, animations, button state, cursor, visible, then five lists for texts (position, size, font, alignment, text), button guide and wide-screen scale.

| View | Offsets |
|---|---|
| OptionTopView | cursor 124, texts[10] 26C (5 to 9 are the help lines) |
| OptionSoundView | cursor 12C |
| OptionDestinyDrawView | cursor A8 |
| OptionEditView | positions 38, cursor 108, text positions 110, sizes 17C, fonts 1E8, alignment 20C, texts 230, scale 258, "new" marks[2] 268, is new[2] 270 |
| OptionDsLinkView | models[7] 0, layouts[2] 1C, positions[7] 24, animations[2] 78, text positions[5] 84, sizes C0, fonts FC, alignment 110, texts 124, link object 13C, data to send[4] 140, scale 148 |
| OptionSummonCameraView | models[10] 0, positions[5] 28, animations[15] 64, item state[2] A0, cursor A8, visible AC, text positions[5] B0, sizes EC, fonts 128, alignment 13C, texts 150, scale 168 |
| ProfileDataView | cursor 124, page 130 |
| StoryView | animations 1C, button state A4, cursor B0, texts[4] 43C (2 and 3 are the help lines) |
| StorySelectView | animations 60, button state 15C, cursor column 16C, row 170 |
| StoryInterView (0x2B4) | text groups 0, models[13] 4, second models[13] 38, animations[6] 6C, resource 84, button state[3] 12C, cursor 138, ready 13C, texts[6] 200, button guide 218 |
| StoryNextView | animations 38 (two per item), positions[5] 64, item state[5] C0, cursor D4, visible D8, text positions[12] DC, sizes 16C, fonts 1FC, alignment 22C, texts 25C, guide 28C, scale 290 |
| TutorialMenuView | models 0, animations 38 (two per button), button state[3] B0, cursor BC, texts[6] 184 (3 to 5 are the help lines) |
| TuneUpView | positions CC, ready 144, text positions 148, sizes 1D8, fonts 268, alignment 298, texts 2C8, guide 2F8, scale 2FC, "new" marks[3] 300, is new[3] 30C |
| GrandprixView | animations 1A8, button state 490 |

**CPlayerEditView**: 0 models[8], 40 animations (two per row), 60 scroll animation, 6C positions, D4 row state[4], E4 row, E8 loaded, EC text positions, 59C sizes, A4C fonts, BDC alignment, D70 names, EFC top item, F00 number of items, F04 selected, F0C guide, F10 open scale, F14 index, F18 "new" marks, F28 is new[] (8011637C).
**CDWhellEditView**: the same idea, D0 row state[4], E0 row, EF8 top item, EFC number of items, F00 selected, F04 guide, F08 open scale, F0C index, F10 "new" marks, F20 is new[] (80117B38).
**CUnLockView**: 14 positions[2], 30 visible, 54 message, 5C group, 60 number of messages, 64 index, 68 guide, 6C scale.

**CKeyboardWindow**: 0 key models (two per key), 258 key animations, 4A4 question dialog, 4A8 message dialog, 838 key state[73], 95C cursor, 12AC format of the question, 12B0 format of the message, 13D0 question text[0x80], 1450 message text[0x80], 14D0 finished, 14D4 text, 14F3 shown text[0x21], 1514 key of each letter[16], 1554 length of the text, 1558 message is open, 1559 question is open, 155B last letter has two bytes, 155C bytes per letter[16], 159C greatest length, 15B0 done (input is ignored), 15B4 answer (0 first button, 1 second) (800EF27C, 800DA7FC).
**CKeybord**: 4 window, 10 result, 18 titles[2], 22 new profile.

**CPadErrTask** (0x38): 14 file, 1C and 1D two saved global flags (fade, pause), 20 kind of error (1 connection lost, 3 wrong extension), 24 shown, 2D needs an extension[4], 31 needs any extension[4] (8011D5DC).
**CSaveLoadTask** (0x34): 18 done, 19 has an error, 24 status, 28 is an error, 29 and 2A saved flags (font, scene), 2C step (8011A104). `CSaveLoadTask_GetResult` returns an s32.
**CDVDErrTask** (0x58): 14 kind of error, 18 models[2], 20 matrix, 57 visible (8011B014).
**CWiiRemoteSave**: 4 texts[8], 24 names[4], 34 state, 38 menu data, 3C view, 44 cursor, 45 number of slots, 48 slot dialog, 4C question dialog, 50 message dialog, 58 text groups, 5C slots[4] {remote, connected}, 64 title, 68 help texts[2], 70 title of the save data. View: 5C cursor position, 68 numbers[4], A8 text groups, AD and AE visible flags, B0 progress position, C8 scale (800E0784).

## Menus: cards, deck, tune-up

**CCardInfoWindow** (the page "Card Details"): 0 models[3] {model, position, visible}, 3C thumbs[126], 234 thumb, 238 card record, 23C s32 number owned, 240 title, 245 loaded, 248 text groups, 24C parts[3] {model, position, visible, animations, count}, 2A0 text, 2A4 texts[4], 2B4 scale, 2C0 guide, 2C8 "new" mark, 2CC is new, 2D0 resource (800CFC48).
**CCardDetailPanel** (the small box): 0 ready, 4 resource, 8 frames[2] {model, position}, 28 icons[3] of 0x1C, 7C "new" mark, 80 thumb, 84 u8 card id, 85 is a monster, 88 values[3], A0 level, A8 description, B0 name, B8 ability (each a text and its text pane), C0 text for cards that are no monster, C8 offset of the mark, D4 scale (8010E728).
**CCardListPanel**: 1D8 cursor position, 1E4 cursor visible, 1F0 slots[4] of 0x2C8, D10 locks[4], DC0 tab names[4], DD1 hide the number in the deck, DD2 Destiny Draw card, DD4 scale, DE0 resource. A slot: 8 position, BC show the lock, BD is new, BE selected, 2BC selection model, 2C4 Destiny Draw model (800C876C, 800C9500).
**CCardSet**: BD8 greatest deck size, BDC cards in the trunk, BE0 cards in the deck, BE4 different cards in the trunk (**uncertain**), BE8 saved counts[3], BF4 trunk list, DEC deck list, 1DEC and 1FE4 saved lists, 2FE4 shown card ids, 31DC shown index, 33D4 number shown, 33E4 number per kind[4] (800D06B0).
800C99D8 returns the list of card ids and 800C99E4 their number. `CScrollList_Set(self, items, count)` takes them in this order (800D36F0).
**CCardShop**: 0 state, 1 kind of waiting, 2 next state, 3 waiting, 4 card set, 8 menu data, C list panel, 10 dialog, 14 shop list, 18 scroll list, 1C category, 1D dialog cursor, 20 windows[1], 28 text panes, 2C card box, 30 texts[2], 38 money, 3C title, 40 and 44 help texts, 48 guide, 4C scale, 58 resource, 5C help for the Classic Controller (800CA690).
**CDestinyDraw**: 0 to 3 as in CCardShop, 4 menu data, 8 deck view, C dialog, 10 cursor, 11 dialog cursor, 14 thumb, 18 its place, 1C deck, 20 resource, 24 title, 28 help text (800DB5D0).

**CDeckView**: 4 cards[25] of 0x200, 3204 buttons[6] of 0x28 {model, position, animations}, 32F4 parts[3], 3328 cursor position, 3340 card kind models[25], 33A4 and 33A8 text groups, 33BB selected button, 33BC recipe name, 33C4 scale, 33D0 resource, 33D4 and 33D8 guides, 33DC "new" marks[6] (800D31C0, 800D1FD4).
**CDekkiRecipeList**: 0 focus, 4 recipes, 8 scroll list, C deck view, B0 and B4 texts, B8 list mode, 314 changed, 318 card data for the deck view, 320 card at the cursor (800D6218).
**CDekkiRecipeWriteMain**: 4 done, 5 next state, 6 saving, 7 closing, 8 recipe list, C question dialog, 10 message dialog, 14 save task, 18 dialog cursor, 1C state, 24 keyboard, 28 titles[2], 30 help texts[2], 38 message[0x80] (800DA7FC).
**CDekkiEditView**: 4 one icon {model, position, visible}, 1C animations[2], 2C shown icon, 30 text groups, 3C texts[4] (44 and 48 are the formats of the counts), 4C scale, 58 deck guide, 5C trunk guide, 60 button guide, 64 resource (800D8ED0).
**CDekkiTuneMenu**: 4 state, 5 next page, 6 page, 7 loaded, 8 edit tab, 9 edit cursor, C page object, 10 card set, 14 menu data, 18 view, 20 titles[7], 3C question dialog, 40 dialog cursor, 44 message dialog, 48 text, 4C question texts[2] (800D6DC8). The page classes share four virtual functions: 8 load, C run, 10 draw, 14 release.
**CDekkiTuneMenuView**: 0 button models[5], 14 layouts[5], 28 animations[30], A0 resource, A8 positions[5], 104 visible, 108 text positions[10], 180 sizes, 1F8 fonts, 220 alignment, 248 texts, 270 scale, 27C guide, 280 "new" mark, 284 has a new card (800D5714).

**CDwhellTuneMenu**: 4 state, 5 page state, 6 page, 8 page object, C view, 10 menu data, 14 menu view, 1C titles, 70 editing is done (800DC5CC). View: 0 models[3], C layouts[3], 18 animations[4], 28 resource.
**CDwhellTuneCngMain**: 10 cursor, 20 s16 bike ids[] (800DC67C).
**CDwhellTuneEditMain**: 14 state, 16 slot, 1C card set, 24 tab, 2C recipe {bike, number of slots, cards, bike values, owned bikes, name}, 44 title, 48 and 50 help texts[2], 5C bike cursor, 60 number of bikes, 66 bikes[16], 88 bike names[16], CC card counts[150], 324 help for the Classic Controller, 328 help index (800CCBBC, 800CBEF0).
**CDwhellTuneView**: 74 parts of 0x14 {model, position, animations}, EC thumbs[5], 104 cards[5], 1A4 scale, 1B0 guide, 20A preview ready, 20B preview delay, 20C "new" mark, 210 is new[16] (800CE610).
**CTestRiding**: 0 to 3 as in CCardShop, 4 menu data, 8 view, C course, D start the ride, 10 course names[13], 44 course is new[13], 51 course is open[13]. View: 8 parts[2], 28 frame animation, 2C guide, 30 text groups, 34 course model, 38 its position, 48 course name, 50 scale, 5C resource, 60 "new" mark, 64 course is new (800DE474, 800DEF60).
**CRidePreview**: 8 camera file, C camera resource, 20 bike files[6] of 0x18, D8 bikes[3] of 0x48, 1C4 motion file, 1C8 rider files[4] {file, buffer, character, costume, used}, 208 rider models[2], 210 motions[2], 218 shown file[2], 220 rider file, 224 shown, 228 character, 22A costume, 22C rider state, 241 locked (8010CCF0).

## Menus: match-up, grand prix, opening

**CMatchUpTask** (0x70): 14 race settings, 18 entry, 1C opponents, 20 deck for one player and the computer, 24 for two, 28 for up to four, 34 Duel Runner, 38 child, 3C running, 40 step of the entry, 44 number of players, 48 loading, and three pointers to member functions: 4C init, 58 run, 64 draw (800F7DD8, 800F7C18).
**Match-up top view**: 0 models[14], 38 animations (six per item), B4 positions[7], 110 item state[5], 124 cursor, 128 visible, 12C text positions[12], 1BC sizes, 24C fonts, 27C alignment, 2AC texts, 2DC guide, 2E0 scale (8011C734).
**CMatchUpEntry**: 0 phase, 8 frames[4], 28 pictures[17], 138 message picture, 148 back, 150 text groups, 154 texts[20], 1A4 texts of the states[5], 1B8 players[4] of 0x24, 248 owner of the message, 250 number of players, 268 resource, 26C and 27C guides[4], 28C scale, 298 records[4] of 0x2C, 348 dialog, 34C message step, 350 number joined, 354 cancelled, 355 decided (801101C4, 80112E20).
A player: 0 record, 4 panel picture, 10 number picture, 18 and 1C button guides (pad number at 18). A record: 1 joined, 2 group, 3 item, 4 slot, 8 pad, 14 lists[3] {names, count}.
**CMatchUpRaceSettings**: 8 rows[6] {model, position, animations, count}, 68 text groups, 6C pictures[7], 88 course model, 8C animations[14], C4 picture position, D0 texts[43], 17C row, 180 cursor[], 19C accepted, 19D music on, 1A0 resource, 1A4 "new" marks[3], 1B0 guide, 1B4 wide-screen, 1B8 scale, 1BC course is new[13], 1C9 course is open[13], 1D6 music is new[3], 1D9 any new music (800F9E90, 800F93D8).
**CMatchUpOpponentSelect**: C texts, 10 names[15], 4C name of a locked one, 58 start text, 5C text for the rest, 6C cursor, 118 models of locked ones, 288 positions[17], 354 accepted, 460 selected[15], 49C number of opponents, 4A0 number selected, 4A8 voice, 4AC open[15], 4F4 scale, 4F8 preview visible, 4F9 preview wait, 4FA character, 4FC number of players, 500 offset of the mark, 50C "new" marks[15], 548 is new[15], 557 can start (800F4F20, 800F5DE0).
**CMatchUpRecipeSelect2P**: 8 text groups, 34 recipe[2], 44 and 6C models[10], EC animations[16], 12C thumbs[2][25], 464 recipes[2][25], 52C guide (80107BF8).
**CMatchUpRecipeSelect4P**: 4 text groups, 38 recipe[], 50 models[22], A8 models[62], 1A0 animations[64] (16 per player), 2A0 animations[4], 2B0 thumbs[4][25], 7A0 number of players, C04 recipes[4][32], E18 guide (8010A860).
**CMatchUpRunnerSelect**: 8 text groups, 168 s16 bikes[4][16], 1E8 number of bikes, 21C and 264 models[18], 2AC and 2CC animations, 3CC preview, 3D0 s16 suits[4], 3D8 guide (80108E44).

**Grand prix**: CGPOverTask 24 file, 28 music handle. CGPInterView 224 titles[19], 270 course names[13]. CGPClearView 0 models[5], 14 position models[5], 28 resource, 2C animations[4], 3C positions, 7C visible, 80 scale. CGPOverView 0 text groups, 4 models[3], 10 position models[3], 1C animations[2], 24 positions[3], 5C visible, 60 text index, 64 text, E8 scale.

**CPrologue**: 4 lines, 8 number of lines, C space between lines, 10 model, 18 position, 24 scale, 30 text groups, 34 hold frames, 38 state, 3C fade alpha, 44 music handle. A line (0x14): x 0, y 8, visible C, text 10 (800D4A6C, 800D4804).
**COpening**: 4 archive, 8 movie text, C model files, 10 cut files, 14 effect files (three per effect), 18 number of model files, 1C number of effects, 20 cuts, 24 current cut, 28 number of cuts, 30 scene resource, 34 resources[100], 1C4 models[100], 354 sub-models[100], 4E4 and 674 animation sets[100], 804 matrices[100], 1AC4 sky, 1AC8 effect ids, 1ACC effects[100], 1C5C sound handle. A cut: 15F4 model number of each effect[100], 1784 matrix number[100] (800EB930, 800EC7B4).
**CKonamiLogo**: 14 phase, 1C fading in, 20 fading out, 24 may be skipped, 28 alpha, 2C was skipped (800E70A0).
**CWarningLogo**: 4 view, 8 running, 10 step. **CStaffRoll**: 0 state, 4 next state, 8 fade frame (60 frames), C file, 28 model, 2C animations[3], 38 resource, 54 sound handle (800E44A0).

## Libraries

**Resources of NW4R models**
- ResNodeData: name 8, id C, matrix id 10, scale 20, rotation 2C (degrees), position 38, parent matrix 5C, first child 60, next 64.
- ResMdlData: name 48, information 4C. ScnMdlSimple: world matrix EC, u16 number of matrices 102. ScnMdl has two functions to remove an animation: slot 38 by object, 3C by kind (80024B98).
- ResMatData: fur 34, user data 38, display list 3C, texture objects 40, palettes 144, texture matrices 1A8, channels 3F0. ResShpData: current matrix 8, vertex description 30, flags 34, position list 48.

**NW4R sound**: this version is older than the one in `libs/ogws`. SeqArgType: none 0, u8 1, s16 2, variable length 3, random 4, variable 5.
- SoundArchivePlayer: archive 10, groups 14, file manager 18, callbacks 1C and 24, tracks 2C, number of players 38, players 3C, managers for sequence, stream and wave sounds 40 / 68 / 90 with a mutex at +10, track allocator B8, stream buffers C4, parser DC, setup buffer E0 and E4 (80208E78). SoundPlayer: size 5C.
- SoundThread: message queue 320, mutex 354, callback lists 378 and 384, tick 390. PlayerHeap (0x20): sound 4, player 8, start C, end 10, next free 14, list node 18.
- StrmPlayer: stream information DC, prepared 11F, number of tracks 828, channels 82C, channel data from 834 (0x34 each), tracks from B74 (0x38 each). One channel needs 0xA000 bytes of buffer. StrmSound: size 10C0.
- SoundActor: parameters (volume, pitch, pan) 48, players[4] 8. Sound3DActor: manager 58, archive player 5C, user value 60, position 64, velocity 70. The ambient parameter block is 0x7C bytes: a SoundParam of 0x1C and four voices.
- Voice: active 9C, starting 9D, started 9E, paused 9F, pausing A0, priority A4, list node 114. RemoteSpeaker: busy 5, state 8, user command C, own command 10, channel 34.

**Sound driver (Sdy)**: configuration: data path 8, allocate C, allocate aligned 10, free 14 (8005B4F0). `lbl_8030BB80` is an ambient parameter block that keeps the last 3D result.

**Particles (Bpc)**
- The file context (0x8210 bytes): path 0, texture names[64][0x200] 200, number of textures 8200, z buffer 8204, format of the root curve 8208, ticks per frame 820C: 25 fps = 240, 30 = 200, 50 = 120, 60 = 100, anything else 200 (801BD088).
- Values of keys can also be four integers. The mode of a track (repeat, interpolation, absolute time, ratio) is a set of bits.
- Node definition: corners[4] 2C0 and colours[4] 4C0, tracks of 0x80 bytes. The alpha of constant colours is multiplied by 255 after loading.
- 803B5EB8: draw functions by node type. 80262578 and 80262568: order 0, 2, 1, 3 of corners and colours. A group draws at most 236 particles.
- Emission from 10: a burst has the number of keys at 1C and keys at 20; a cycle has mode 10, has a delay 14, delay 18, range 1C. Probably a union (**uncertain**).

**Wireless (MPWork, 0xF7C0 bytes)**: configuration 0 (aligned to 32), addresses of the members[16] C7F2, own number C7E0 (0 = parent), reason of the disconnect[16] DA40, tsf values DB34 to DB50, time of the next frame E318, send lists[8] E33C, sent list E3BC, free list E3CC, list nodes[32] E3DC, callback buffers[32] E968 and their queue F568, received frames[32] F608 and their queue F708 (801F24A8, 801F4FC8).
- MPConfig: ports[16] B4 {callback, priority, argument}. MPIndication type: 3 data, 4 connected, 5 disconnected.
- WDNotification type: 0 connected, 1 disconnected, 3 beacon done, 5 frame. From 8: address, own number, length or reason, two bytes, data[0x80].

**Home Button menu**: layout file 4, home.csv 8, icon C, sound file 10, config.txt 14, SpeakerSe.arc 18, data block of the game 1C, sound memory 5C, black screen 68, text panes[60] BC, controllers[4] 1AC (0x18 each, battery at +14), callback of the connection 20C, layout 238, pane manager 250, draw information 258, controllers 2AC, fader 454, alarms 468 / 528 / 5E8, reverb 634, time of the fade-out sound 79C; size 7A0 (801C8C20). The thread stack of its sound part is 0x4000 bytes.
- Layout material (0x5C): name 4, animations 18, colours[3] 24, constant colours[4] 3C, sizes 4C and 50, set by the user 54, data 58. Window: content margin D4, content E4. Pane: flags CF (bit 0 visible).

**C++ exception runtime**
- Throw context: float registers 0, registers 200, condition register 280, stack 284, frame 288, stack at the throw 28C, return address 290, type 294, object 298, destructor 29C, catch block 2A0.
- Exception information: record 0, function 4, action 8, code C, data 10, toc 14; the action iterator adds stack 18, frame 1C, r31 20. Catch block: object 0, type 4, destructor 8, place C, copied pointer 10, stack 14.
- Record flags: bits 11 to 15 saved registers, 6 to 10 saved float registers, bit 4 has a frame pointer, bit 3 large table, bit 1 floats saved as pairs (8014F20C).
- 803B1A78 and 803B1A7C keep the state of `strtok`.

**System library**: 80128DB4 starts another program; petari names it `__OSLaunchNextFirmware`. 801740EC is the fast form of the connection start, so its name `WPADStartSimpleSync` is **uncertain**. 8016CD50 is probably `NANDSimpleSafeCloseAsync` (**uncertain**). EXIControl is 0x40 bytes.
