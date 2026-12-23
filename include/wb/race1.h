#include "types.h"
#include "m2c_macros.h"
/* race1: 0x80040000-0x80078000. Offsets are hexadecimal and come from the code.
 * Gaps are unkXX arrays. Classes of other regions are void * with the class name in the comment. */
#ifndef RACE1_H
#define RACE1_H

/* three floats */
typedef struct RaceVec3 {
    f32 x; /* 0x0 */
    f32 y; /* 0x4 */
    f32 z; /* 0x8 */
} RaceVec3; /* size 0xC */

/* one racer entry of RaceSetup; stride 0x34 */
typedef struct RaceSetupRacer {
    u8 unk0[0x4];
    s32 characterId; /* 0x4 */
    u8 unk8[0x8];
    s32 gridNo; /* 0x10 */
    s32 padNo; /* 0x14 */
    s32 unk18; /* 0x18 */
    s32 controlType; /* 0x1C 1 = computer */
    s16 speedLevel; /* 0x20 */
    s16 accelLevel; /* 0x22 */
    s16 handlingLevel; /* 0x24 */
    s16 tuneLevel3; /* 0x26 */
    u8 unk28[0xC];
} RaceSetupRacer; /* size 0x34 */

/* what the menu asks for; end not known */
typedef struct RaceSetup {
    s32 mode; /* 0x0 0 normal, 1 survival, 2 tutorial, 3 time attack, 4 direct start */
    s32 subMode; /* 0x4 */
    u32 flags; /* 0x8 */
    s32 lapCount; /* 0xC */
    s32 racerCount; /* 0x10 */
    s32 stageNo; /* 0x14 */
    s32 bgmNo; /* 0x18 */
    s32 tutorialLesson; /* 0x1C */
    u8 unk20[0x9];
    u8 flag29; /* 0x29 */
    u8 summonCamera; /* 0x2A */
    u8 unk2B[0x1];
    RaceSetupRacer racers[8]; /* 0x2C */
} RaceSetup; /* size not known, at least 0x1CC */

/* one path of a .pth file */
typedef struct StagePathCurve {
    s32 *pointCount; /* 0x0 points to the count word; segments = count / 3 */
    RaceVec3 *points; /* 0x4 */
    s32 reversed; /* 0x8 */
} StagePathCurve; /* size 0xC */

typedef struct StagePath {
    void *file; /* 0x0 */
    void *header; /* 0x4 count at +4 */
    StagePathCurve *curves; /* 0x8 */
} StagePath; /* size 0xC */

/* stripped triangle vertex, also carries the triangle data */
typedef struct HitVertex {
    RaceVec3 pos; /* 0x0 */
    RaceVec3 normal; /* 0xC */
    u32 attr; /* 0x18 low bits: surface mask; 0x10000000 and 0x20000000: skip; 0x40000000: no triangle */
} HitVertex; /* size 0x1C */

typedef struct HitStrip {
    s32 firstVertex; /* 0x0 */
    s32 vertexCount; /* 0x4 */
} HitStrip; /* size 0x8 */

/* box record in the HIT file */
typedef struct HitBox {
    RaceVec3 min; /* 0x0 */
    RaceVec3 max; /* 0xC */
    s32 stripCount; /* 0x18 */
    s32 firstStrip; /* 0x1C */
    s32 child[8]; /* 0x20 -1 none */
} HitBox; /* size 0x40 */

/* HIT file header */
typedef struct HitHeader {
    s32 version; /* 0x0 */
    s32 vertexCount; /* 0x4 */
    s32 stripCount; /* 0x8 */
    s32 boxCount; /* 0xC */
    f32 unk10[6]; /* 0x10 */
} HitHeader; /* size 0x28 */

/* run time box */
typedef struct HitNode {
    HitBox *box; /* 0x0 */
    HitStrip *strips; /* 0x4 */
    HitVertex *vertices; /* 0x8 */
    void *child[8]; /* 0xC HitNode */
    RaceVec3 center; /* 0x2C */
    RaceVec3 half; /* 0x38 */
    u8 unk44[0x18];
    HitVertex *hitVertex; /* 0x5C */
} HitNode; /* size 0x60 */

/* test segment and its result */
typedef struct HitRay {
    RaceVec3 start; /* 0x0 */
    RaceVec3 end; /* 0xC */
    u32 mask; /* 0x18 */
    s32 ownerId; /* 0x1C */
    RaceVec3 hitPos; /* 0x20 */
    RaceVec3 hitNormal; /* 0x2C */
    f32 hitRate; /* 0x38 1.0 = no hit */
    u32 hitAttr; /* 0x3C */
    u8 hit; /* 0x40 */
    u8 unk41[0x3];
    HitVertex *lastVertex; /* 0x44 tried first in the next frame */
} HitRay; /* size 0x48 */

typedef struct StageHit {
    void *file; /* 0x0 */
    HitHeader *header; /* 0x4 */
    HitVertex *vertices; /* 0x8 */
    HitStrip *strips; /* 0xC */
    HitBox *boxes; /* 0x10 */
    HitNode *nodes; /* 0x14 */
    f32 hitRate; /* 0x18 */
    HitVertex *hitVertex; /* 0x1C */
    u8 unk20[0x4];
    void *buffer; /* 0x24 0x1F40 bytes */
} StageHit; /* size 0x28 */

/* size from the allocation in Stage_Init */
typedef struct HitGroup {
    s32 count; /* 0x0 */
    StageHit **hits; /* 0x4 */
    u8 unk8[0x4];
} HitGroup; /* size 0xC */

/* visibility box of an area */
typedef struct StageAreaBox {
    s32 nodeId; /* 0x0 */
    RaceVec3 center; /* 0x4 */
    RaceVec3 min; /* 0x10 */
    RaceVec3 max; /* 0x1C */
    RaceVec3 rot; /* 0x28 */
} StageAreaBox; /* size 0x34 */

typedef struct Stage {
    void *res; /* 0x0 RaceResource */
    void **areaModels; /* 0x4 */
    void **cullers; /* 0x8 */
    void **areaAnims; /* 0xC */
    s32 modelCount; /* 0x10 */
    s32 areaCount; /* 0x14 */
    u8 hasBase; /* 0x18 */
    u8 unk19[0x3];
    void *skyModel; /* 0x1C */
    void *posModel; /* 0x20 */
    void *drawPointModel[30]; /* 0x24 */
    void *drawPointAnim[30]; /* 0x9C */
    u8 unk114[0xF0];
    void *actionPointRes; /* 0x204 */
    void *actionPointModel[20]; /* 0x208 */
    u8 unk258[0x1A0];
    f32 goalMtx[3][4]; /* 0x3F8 */
    u8 unk428[0x4];
    StageHit *hit; /* 0x42C */
    HitGroup *hitGroup; /* 0x430 */
    StagePath *path; /* 0x434 */
    StagePath *aiPath; /* 0x438 */
    StagePath *outlineLeft; /* 0x43C */
    StagePath *outlineRight; /* 0x440 */
    RaceVec3 goalPostLeft; /* 0x444 */
    RaceVec3 goalPostRight; /* 0x450 */
    f32 goalCoursePos; /* 0x45C */
    u8 reversed; /* 0x460 */
    u8 unk461[0x3];
    s32 drawPointCount; /* 0x464 */
    RaceVec3 drawPointPos[30]; /* 0x468 */
    f32 drawPointMtx[30][3][4]; /* 0x5D0 */
    s16 drawPointFlags[30]; /* 0xB70 */
    s16 drawPointTimer[30]; /* 0xBAC */
    s32 actionPointCount; /* 0xBE8 */
    RaceVec3 actionPointPos[20]; /* 0xBEC */
    f32 actionPointMtx[20][3][4]; /* 0xCDC */
    s16 actionPointFlags[20]; /* 0x109C */
    s16 actionPointTimer[20]; /* 0x10C4 */
    s16 visibleListA[30][30]; /* 0x10EC */
    s16 visibleListB[30][30]; /* 0x17F4 */
    StageAreaBox areaBox[30]; /* 0x1EFC */
    u8 areaVisible[30]; /* 0x2514 */
    u8 unk2532[0x3C6];
    s32 stageNo; /* 0x28F8 */
    u32 flags; /* 0x28FC 0x100 goal line visible, 0x400 lens flare off */
    f32 courseLength; /* 0x2900 */
    f32 *segmentLength; /* 0x2904 */
    f32 goalDistance; /* 0x2908 */
    u8 bikeColor[3][3]; /* 0x290C */
    u8 unk2915[0x3];
    void *lensFlare; /* 0x2918 */
    s32 viewCount; /* 0x291C */
    u8 unk2920[0x4]; /* first byte: lens flare on */
} Stage; /* size 0x2924 */

typedef struct RaceRanking {
    RaceSetup *setup; /* 0x0 */
    Stage *stage; /* 0x4 */
    void *race; /* 0x8 RaceManager */
    void *tutorialStep; /* 0xC */
    s32 frame; /* 0x10 */
    s32 lap[8]; /* 0x14 */
    s32 maxLap[8]; /* 0x34 */
    f32 coursePos[8]; /* 0x54 */
    f32 progress[8]; /* 0x74 */
    u8 unk94[0x20];
    f32 prevProgress[8]; /* 0xB4 */
    s32 time[8]; /* 0xD4 */
    u32 flags[8]; /* 0xF4 1 new lap, 0x100 retired, 0x200 finished */
    RaceVec3 direction[8]; /* 0x114 */
    s32 racerAtPlace[8]; /* 0x174 */
    s32 place[8]; /* 0x194 */
    s32 retiredRacer[8]; /* 0x1B4 */
    s32 retiredCount; /* 0x1D4 */
    s32 finishedCount; /* 0x1D8 */
    u8 unk1DC[0x8];
    f32 startPos; /* 0x1E4 */
    f32 goalPos; /* 0x1E8 */
    s32 wait; /* 0x1EC */
    s32 lapTime[3]; /* 0x1F0 */
    u8 unk1FC[0x4];
    s32 lapBonus[8]; /* 0x200 */
    u8 unk220[0x4];
} RaceRanking; /* size 0x224 */

/* one pad for one frame, also the replay format */
typedef struct InputRecord {
    s8 steer; /* 0x0 */
    u8 unk1[0x1];
    u16 buttons; /* 0x2 */
} InputRecord; /* size 0x4 */

typedef struct ReplayRecorder {
    u32 randomSeed; /* 0x0 */
    s32 frame; /* 0x4 */
    InputRecord *records[4]; /* 0x8 36000 records each */
    s32 endFrame; /* 0x18 */
} ReplayRecorder; /* size 0x1C */

typedef struct CRaceBikeCtrlBase {
    void **vtable; /* 0x0 +8 Reset, +0xC Update */
} CRaceBikeCtrlBase; /* size 0x4 */

/* end not known */
typedef struct CRacePlayerCtrl {
    void **vtable; /* 0x0 */
    u8 unk4[0x4];
    s16 disabledButtons; /* 0x8 */
    u8 unkA[0x2];
    s32 replay; /* 0xC */
    s32 racerNo; /* 0x10 */
    s32 padNo; /* 0x14 */
    ReplayRecorder *recorder; /* 0x18 */
    u8 unk1C[0x4];
    s16 timer20; /* 0x20 */
    s16 timer22; /* 0x22 */
    u8 unk24[0x1];
    u8 accelLocked; /* 0x25 */
} CRacePlayerCtrl; /* size not known, at least 0x26 */

/* 0x1B0 or more */
typedef struct CRaceAICtrl {
    void **vtable; /* 0x0 */
    void *race; /* 0x4 RaceManager */
    u8 unk8[0x4];
    Stage *stage; /* 0xC */
    StagePathCurve *path; /* 0x10 */
    StagePathCurve *outlineLeft; /* 0x14 */
    StagePathCurve *outlineRight; /* 0x18 */
    s32 lane; /* 0x1C */
    u8 autoDrive; /* 0x20 */
    u8 temporary; /* 0x21 */
    u8 unk22[0x2];
    f32 lanePos; /* 0x24 */
    u8 unk28[0x4];
    f32 courseWidth; /* 0x2C */
    u8 unk30[0x4];
    f32 steer; /* 0x34 */
    f32 steerPart[3]; /* 0x38 */
    f32 throttle; /* 0x44 */
    f32 brake; /* 0x48 */
    RaceVec3 pos; /* 0x4C */
    RaceVec3 prevPos; /* 0x58 */
    u8 unk64[0x30];
    RaceVec3 moveDir; /* 0x94 */
    u8 unkA0[0xC];
    RaceVec3 facing; /* 0xAC */
    u8 unkB8[0x3C];
    s32 segment; /* 0xF4 -1 unknown */
    u8 unkF8[0x10];
    f32 speed; /* 0x108 */
    f32 prevSpeed; /* 0x10C */
    u8 unk110[0x8];
    f32 radius; /* 0x118 */
    f32 turnRate; /* 0x11C */
    u8 unk120[0x68];
    s32 framesSinceCard; /* 0x188 */
    u8 unk18C[0xC];
    void *aiCard; /* 0x198 AICardData */
    s32 racerNo; /* 0x19C */
    void *difficultySet; /* 0x1A0 */
    s32 phase; /* 0x1A4 */
    s32 tier; /* 0x1A8 */
    s32 cardCooldown; /* 0x1AC */
} CRaceAICtrl; /* size not known, at least 0x1B0 */

typedef struct G3dResource {
    void *resFile; /* 0x0 nw4r::g3d::ResFile */
} G3dResource; /* size 0x4 */

/* one of 96 */
typedef struct SoundSlot {
    void *handle; /* 0x0 */
    u8 used; /* 0x4 */
    u8 paused; /* 0x5 */
    u8 unk6[0x2];
    f32 volume; /* 0x8 */
    f32 pitch; /* 0xC */
    u8 unk10[0x1];
    u8 category; /* 0x11 */
    u8 isVoice; /* 0x12 */
    u8 mode13; /* 0x13 */
} SoundSlot; /* size 0x14 */

/* one of 24 */
typedef struct LoopSound {
    u8 unk0[0x1C]; /* 0x0 */
} LoopSound; /* size 0x1C */

/* one of 8 */
typedef struct EngineSound {
    u8 unk0[0x28]; /* 0x0 */
} EngineSound; /* size 0x28 */

typedef struct SoundManager {
    SoundSlot slots[96]; /* 0x0 */
    u8 group; /* 0x780 0xFF none */
    u8 systemReady; /* 0x781 */
    u8 groupReady; /* 0x782 */
    u8 unk783[0x1];
    f32 categoryVolume[4]; /* 0x784 */
    u8 paused; /* 0x794 */
    u8 unk795[0x3];
    s32 loopSoundCount; /* 0x798 */
    LoopSound loopSounds[24]; /* 0x79C */
    u8 unkA3C[0x368];
    u8 engineListenerFlag; /* 0xDA4 */
    u8 engineListenerActive; /* 0xDA5 */
    u8 unkDA6[0x2];
    RaceVec3 engineListenerPos; /* 0xDA8 */
    u8 unkDB4[0x30];
    EngineSound engineSounds[8]; /* 0xDE4 */
} SoundManager; /* size 0xF24 */

/* BikeParam%02d.txt; comments give the key in the file (spelling as in the game) */
typedef struct BikeParam {
    f32 maxSteerAng; /* 0x0 MaxSteerAng */
    f32 minSteerAng; /* 0x4 MinSteerAng */
    f32 maxBikeAng; /* 0x8 MaxBikeAng */
    RaceVec3 center; /* 0xC Center */
    f32 weight; /* 0x18 Weight */
    RaceVec3 iMoment; /* 0x1C IMoment */
    RaceVec3 rearCamPos; /* 0x28 RearCamPos */
    f32 monsterPos; /* 0x34 MonsterPos */
    s16 susType; /* 0x38 SusType */
    s16 engineSE; /* 0x3A EngineSE */
    f32 scale; /* 0x3C Scale */
    s32 tuboType; /* 0x40 TuboType */
    RaceVec3 turboPos0; /* 0x44 TurboPos0 */
    RaceVec3 turboPos1; /* 0x50 TurboPos1 */
    RaceVec3 turboPos2; /* 0x5C TurboPos2 */
    RaceVec3 turboPos3; /* 0x68 TurboPos3 */
    RaceVec3 turboPos4; /* 0x74 TurboPos4 */
    RaceVec3 turboPos5; /* 0x80 TurboPos5 */
    RaceVec3 turboPos6; /* 0x8C TurboPos6 */
    u8 unk98[0xC];
    f32 turoboSize; /* 0xA4 TuroboSize */
    RaceVec3 backPos0; /* 0xA8 BackPos0 */
    RaceVec3 backPos1; /* 0xB4 BackPos1 */
    RaceVec3 backInt0; /* 0xC0 BackInt0 */
    RaceVec3 backInt1; /* 0xCC BackInt1 */
    RaceVec3 backPos0Rev; /* 0xD8 BackPos0Rev */
    RaceVec3 backPos1Rev; /* 0xE4 BackPos1Rev */
    RaceVec3 backInt0Rev; /* 0xF0 BackInt0Rev */
    RaceVec3 backInt1Rev; /* 0xFC BackInt1Rev */
    f32 torque; /* 0x108 Torque */
    f32 maxRPM; /* 0x10C MaxRPM */
    s32 gearCnt; /* 0x110 GearCnt */
    f32 gearRatio0; /* 0x114 GearRatio0 */
    f32 gearRatio1; /* 0x118 GearRatio1 */
    f32 gearRatio2; /* 0x11C GearRatio2 */
    f32 gearRatio3; /* 0x120 GearRatio3 */
    f32 gearRatio4; /* 0x124 GearRatio4 */
    f32 gearRatio5; /* 0x128 GearRatio5 */
    f32 gearRatio6; /* 0x12C GearRatio6 */
    f32 gearRatio7; /* 0x130 GearRatio7 */
    f32 gearRatio8; /* 0x134 GearRatio8 */
    f32 gearRatio9; /* 0x138 GearRatio9 */
    f32 gearRatio10; /* 0x13C GearRatio10 */
    f32 gearRatio11; /* 0x140 GearRatio11 */
    f32 gearRatio12; /* 0x144 GearRatio12 */
    f32 gearRatio13; /* 0x148 GearRatio13 */
    f32 gearRatio14; /* 0x14C GearRatio14 */
    f32 gearRatio15; /* 0x150 GearRatio15 */
    u8 unk154[0x10];
    f32 tireRadiusF; /* 0x164 TireRadiusF */
    RaceVec3 tireGndPosF; /* 0x168 TireGndPosF */
    f32 tireSpringF; /* 0x174 TireSpringF */
    f32 tireBuDumperF; /* 0x178 TireBuDumperF */
    f32 tireRebuDumperF; /* 0x17C TireRebuDumperF */
    f32 tireStaticStrokeF; /* 0x180 TireStaticStrokeF */
    f32 tireBoundLmtF; /* 0x184 TireBoundLmtF */
    f32 tireRebundLmtF; /* 0x188 TireRebundLmtF */
    f32 tireGripMuF; /* 0x18C TireGripMuF */
    f32 tireGripPowerF; /* 0x190 TireGripPowerF */
    f32 tireStandardLoadF; /* 0x194 TireStandardLoadF */
    f32 tireSpaceF; /* 0x198 TireSpaceF */
    f32 tireSlipDumpF; /* 0x19C TireSlipDump */
    f32 tireRadiusR; /* 0x1A0 TireRadiusR */
    RaceVec3 tireGndPosR; /* 0x1A4 TireGndPosR */
    f32 tireSpringR; /* 0x1B0 TireSpringR */
    f32 tireBuDumperR; /* 0x1B4 TireBuDumperR */
    f32 tireRebuDumperR; /* 0x1B8 TireRebuDumperR */
    f32 tireStaticStrokeR; /* 0x1BC TireStaticStrokeR */
    f32 tireBoundLmtR; /* 0x1C0 TireBoundLmtR */
    f32 tireRebundLmtR; /* 0x1C4 TireRebundLmtR */
    f32 tireGripMuR; /* 0x1C8 TireGripMuR */
    f32 tireGripPowerR; /* 0x1CC TireGripPowerR */
    f32 tireStandardLoadR; /* 0x1D0 TireStandardLoadR */
    f32 tireSpaceR; /* 0x1D4 TireSpaceR */
    f32 tireSlipDumpR; /* 0x1D8 TireSlipDump */
    RaceVec3 collOffset; /* 0x1DC CollOffset */
    RaceVec3 collSize; /* 0x1E8 CollSize */
    s32 collPOFCnt; /* 0x1F4 CollPOFCnt */
    f32 collDefPowCoeff; /* 0x1F8 CollDefPowCoeff */
    f32 collDumpCoeff; /* 0x1FC CollDumpCoeff */
    f32 collFricCoff; /* 0x200 CollFricCoff */
    RaceVec3 collPofPos0; /* 0x204 CollPofPos0 */
    RaceVec3 collPofPos1; /* 0x210 CollPofPos1 */
    RaceVec3 collPofPos2; /* 0x21C CollPofPos2 */
    RaceVec3 collPofPos3; /* 0x228 CollPofPos3 */
    RaceVec3 collPofPos4; /* 0x234 CollPofPos4 */
    RaceVec3 collPofPos5; /* 0x240 CollPofPos5 */
    RaceVec3 collPofPos6; /* 0x24C CollPofPos6 */
    RaceVec3 collPofPos7; /* 0x258 CollPofPos7 */
    RaceVec3 collPofPos8; /* 0x264 CollPofPos8 */
    RaceVec3 collPofPos9; /* 0x270 CollPofPos9 */
    RaceVec3 s_collOffset; /* 0x27C S_CollOffset */
    RaceVec3 s_collSize; /* 0x288 S_CollSize */
    s32 s_collPOFCnt; /* 0x294 S_CollPOFCnt */
    f32 s_collDefPowCoeff; /* 0x298 S_CollDefPowCoeff */
    f32 s_collDumpCoeff; /* 0x29C S_CollDumpCoeff */
    f32 s_collFricCoff; /* 0x2A0 S_CollFricCoff */
    RaceVec3 s_collPofPos0; /* 0x2A4 S_CollPofPos0 */
    RaceVec3 s_collPofPos1; /* 0x2B0 S_CollPofPos1 */
    RaceVec3 s_collPofPos2; /* 0x2BC S_CollPofPos2 */
    RaceVec3 s_collPofPos3; /* 0x2C8 S_CollPofPos3 */
    RaceVec3 s_collPofPos4; /* 0x2D4 S_CollPofPos4 */
    RaceVec3 s_collPofPos5; /* 0x2E0 S_CollPofPos5 */
    RaceVec3 s_collPofPos6; /* 0x2EC S_CollPofPos6 */
    RaceVec3 s_collPofPos7; /* 0x2F8 S_CollPofPos7 */
    u8 unk304[0x1C];
} BikeParam; /* size 0x320 */

typedef struct BikeEngine {
    f32 torque; /* 0x0 */
    f32 maxTorque; /* 0x4 */
    s32 gearCount; /* 0x8 */
    f32 gearRatio[20]; /* 0xC */
    f32 wheelRpm; /* 0x5C */
    f32 rpm; /* 0x60 */
    f32 outTorque; /* 0x64 */
    s32 gear; /* 0x68 */
    u8 reverse; /* 0x6C */
    u8 clutch; /* 0x6D */
    u8 unk6E[0x6];
    f32 accelFactor; /* 0x74 */
    f32 maxRpm; /* 0x78 */
    u8 unk7C[0x8];
} BikeEngine; /* size 0x84 */

typedef struct RigidBody {
    f32 mass; /* 0x0 */
    RaceVec3 inertia; /* 0x4 */
    f32 dt; /* 0x10 */
    f32 invDt; /* 0x14 */
    RaceVec3 pos; /* 0x18 */
    RaceVec3 vel; /* 0x24 */
    RaceVec3 force; /* 0x30 */
    RaceVec3 rot; /* 0x3C x and z clamped to 30 degrees, y heading */
    u8 unk48[0x4];
    RaceVec3 angVel; /* 0x4C */
    u8 unk58[0x4];
    RaceVec3 torque; /* 0x5C */
    f32 mtx[3][4]; /* 0x68 */
    RaceVec3 prevForce; /* 0x98 */
    u8 fixed; /* 0xA4 */
    u8 unkA5[0x3];
    f32 maxSpeed; /* 0xA8 */
} RigidBody; /* size 0xAC */

/* one collision point; array starts at BikeCollider +0xB0 */
typedef struct BikeCollPoint {
    RaceVec3 worldPos; /* 0x0 */
    RaceVec3 response; /* 0xC */
    RaceVec3 slide; /* 0x18 */
    void *partner; /* 0x24 BikeCollider that was hit, null for the stage */
    RaceVec3 localPos; /* 0x28 */
    RaceVec3 velocity; /* 0x34 */
    RaceVec3 impulse; /* 0x40 */
    s32 contactFrames; /* 0x4C */
} BikeCollPoint; /* size 0x50 */

typedef struct BikeCollider {
    RaceVec3 offset; /* 0x0 */
    RaceVec3 size; /* 0xC */
    u32 pointCount; /* 0x18 */
    f32 defPowCoeff; /* 0x1C */
    f32 dumpCoeff; /* 0x20 */
    f32 fricCoeff; /* 0x24 */
    RaceVec3 localPoint[10]; /* 0x28 */
    s32 ownerId; /* 0xA0 */
    RigidBody *body; /* 0xA4 */
    f32 rate; /* 0xA8 1 / dt argument */
    u32 activePointCount; /* 0xAC */
    BikeCollPoint points[10]; /* 0xB0 */
    u32 hitMask; /* 0x3D0 */
    f32 hitPower; /* 0x3D4 */
    s32 hitTimer; /* 0x3D8 */
    void *contact[4]; /* 0x3DC BikeCollider */
    s32 contactOwner[4]; /* 0x3EC */
    s32 contactTimer[4]; /* 0x3FC 60 frames */
    f32 impactPower; /* 0x40C */
    f32 prevImpactPower; /* 0x410 */
    RaceVec3 push; /* 0x414 */
    f32 prevInvMtx[3][4]; /* 0x420 */
    f32 invMtx[3][4]; /* 0x450 */
    f32 mtx[3][4]; /* 0x480 */
    u8 unk4B0[0xC];
    RaceVec3 prevMin; /* 0x4BC */
    RaceVec3 prevMax; /* 0x4C8 */
    RaceVec3 boundsMin; /* 0x4D4 */
    RaceVec3 boundsMax; /* 0x4E0 */
    u8 boundsValid; /* 0x4EC */
    u8 pointsValid; /* 0x4ED */
    u8 unk4EE[0x2];
    s32 rayCount; /* 0x4F0 */
    HitRay *rays; /* 0x4F4 */
    f32 scale; /* 0x4F8 */
    f32 defaultMass; /* 0x4FC */
    u8 unk500[0x30];
} BikeCollider; /* size 0x530 */

typedef struct CollisionEntry {
    BikeCollider *collider; /* 0x0 */
    u32 mask; /* 0x4 */
    s32 rayCount; /* 0x8 */
    u8 checkPairs; /* 0xC */
    u8 checkStage; /* 0xD */
    u8 unkE[0x2];
} CollisionEntry; /* size 0x10 */

typedef struct BikeBounds {
    f32 minX; /* 0x0 */
    f32 minZ; /* 0x4 */
    f32 maxX; /* 0x8 */
    f32 maxZ; /* 0xC */
    CollisionEntry *entry; /* 0x10 */
} BikeBounds; /* size 0x14 */

typedef struct RaceCollision {
    s32 count; /* 0x0 */
    CollisionEntry *entries; /* 0x4 ten */
    HitGroup *hitGroup; /* 0x8 */
    BikeBounds *bounds; /* 0xC ten */
} RaceCollision; /* size 0x10 */

/* 0x1E8 or more */
typedef struct RaceMonster {
    void *modelBuffer[2][2]; /* 0x0 detail level, buffer */
    s32 modelBufferSize[2]; /* 0x10 */
    s32 bufferNo; /* 0x18 */
    void *res; /* 0x1C RaceResource */
    void *monsterInfo; /* 0x20 MonsterInfo */
    void *race; /* 0x24 RaceManager */
    void *duel; /* 0x28 RacerDuel */
    void *racer; /* 0x2C Racer */
    u8 unk30[0x4];
    void *modelGroup[2]; /* 0x34 ModelGroup */
    G3dResource *resource[2]; /* 0x3C */
    void *bodyModel[2]; /* 0x44 Model */
    void *bodyMotion[2][4]; /* 0x4C Motion */
    void *bodyBlend[2]; /* 0x6C AnmBlend */
    void *cardModel[2]; /* 0x74 Model */
    void *cardMotion[2][4]; /* 0x7C */
    void *cardBlend[2]; /* 0x9C */
    void *anmSet[2]; /* 0xA4 AnmSet */
    u8 unkAC[0x68];
    s32 prevAnim; /* 0x114 */
    s32 anim; /* 0x118 0 summon, 1 idle, 2 attack, 3 destroy */
    s32 blendFrames; /* 0x11C */
    void *card; /* 0x120 monster card record */
    RaceVec3 summonPos; /* 0x124 */
    RaceVec3 center; /* 0x130 */
    f32 radius; /* 0x13C */
    f32 mtx[3][4]; /* 0x140 */
    RaceVec3 pos; /* 0x170 */
    u8 unk17C[0xC];
    f32 dt; /* 0x188 1/60 */
    s32 cardId; /* 0x18C -1 none */
    s32 prevCardId; /* 0x190 */
    u32 flags; /* 0x194 8 destroy asked, 0x10 synchro, 0x20 skip synchro test */
    u8 unk198[0x4];
    s16 life; /* 0x19C */
    s16 maxLife; /* 0x19E */
    s32 attack; /* 0x1A0 */
    s32 attackShown; /* 0x1A4 */
    s32 defense; /* 0x1A8 */
    s32 defenseShown; /* 0x1AC */
    s16 lastDamage; /* 0x1B0 */
    u8 unk1B2[0x2];
    void *actionA; /* 0x1B4 MonsterAction */
    void *actionB; /* 0x1B8 MonsterAction */
    void *action; /* 0x1BC current */
    void *prevAction; /* 0x1C0 */
    u8 unk1C4[0x2];
    u8 alpha; /* 0x1C6 */
    u8 unk1C7[0x5];
    u8 isMainView; /* 0x1CC */
    u8 unk1CD[0x3];
    s32 fadeTimer; /* 0x1D0 */
    s32 attackSerial; /* 0x1D4 */
    u8 flag1D8; /* 0x1D8 */
    u8 unk1D9[0x3];
    s32 state; /* 0x1DC 0 none, 1 load, 2 summon, 3 idle, 4 attack, 5 destroy asked, 6 destroy, 7 and 8 fade */
    s32 prevState; /* 0x1E0 */
    s32 nextState; /* 0x1E4 */
} RaceMonster; /* size not known, at least 0x1E8 */

/* seven parts per view, then ten shared parts */
typedef struct RaceHud {
    s32 viewCount; /* 0x0 */
    void *card[4]; /* 0x4 RaceCardHud */
    void *life[4]; /* 0x14 RaceLifeHud */
    void *gauge[4]; /* 0x24 RaceGaugeHud */
    void *monster[4]; /* 0x34 RaceMonsterHud */
    void *notice[4]; /* 0x44 RaceNoticeHud */
    void *deck[4]; /* 0x54 RaceDeckHud */
    void *status[4]; /* 0x64 RaceStatusHud */
    void *part74; /* 0x74 */
    void *part78; /* 0x78 */
    void *part7C; /* 0x7C */
    void *part80; /* 0x80 */
    void *part84; /* 0x84 */
    void *racerStatus; /* 0x88 RacerStatusHud */
    void *part8C; /* 0x8C */
    void *part90; /* 0x90 */
    void *result; /* 0x94 RaceResultHud */
    void *message; /* 0x98 */
    s32 resultMode; /* 0x9C draws only the result part */
} RaceHud; /* size 0xA0 */

/* loader of all race files; end not known */
typedef struct RaceResource {
    s32 state; /* 0x0 5 = loaded */
    void *bikeModel[4][8]; /* 0x4 file slots, [detail][entry] */
    void *riderModel[4][8]; /* 0x84 [detail][entry] */
    void *stageModel; /* 0x104 */
    void *stageSky; /* 0x108 */
    void *stagePos; /* 0x10C */
    void *stageArea; /* 0x110 */
    void *stageInfo; /* 0x114 */
    void *stageCam; /* 0x118 */
    void *raceGui[100]; /* 0x11C */
    void *monsterModel[4][32]; /* 0x2AC [detail][card] */
    void *bikeShadow; /* 0x4AC */
    void *drawPointModel; /* 0x4B0 */
    void *actionPointModel; /* 0x4B4 */
    void *introBase; /* 0x4B8 */
    void *chrStartCam; /* 0x4BC */
    void *startCam; /* 0x4C0 */
    void *goalLine; /* 0x4C4 */
    void *summonCam; /* 0x4C8 */
    void *lensFlare; /* 0x4CC */
    void *stageHit; /* 0x4D0 */
    void *stagePath; /* 0x4D4 */
    void *stageAiPath; /* 0x4D8 */
    void *stageOutline[2]; /* 0x4DC */
    void *bikeParamText[8]; /* 0x4E4 */
    void *monsterArchive; /* 0x504 */
    void *raceGuiArchive; /* 0x508 */
    void *effectArchive; /* 0x50C */
    void *raceCommonArchive; /* 0x510 */
    void *stageCommonArchive; /* 0x514 */
    u8 unk518[0x4];
    void *effectHandles; /* 0x51C */
    u8 unk520[0x4];
    s16 cardEffectIndex[12]; /* 0x524 */
    void *modelEffects; /* 0x53C */
    s32 modelEffectCount; /* 0x540 */
    void *effectList; /* 0x544 EffectList */
    void *monsterInfo; /* 0x548 MonsterInfo */
    void *tutorialData; /* 0x54C TutorialData */
    void *aiCardReq; /* 0x550 */
    void *aiCardNG[3]; /* 0x554 */
    void *aiCardPriority[7]; /* 0x560 */
    s32 aiCardProfile[7]; /* 0x57C */
    void *aiDifficult; /* 0x598 */
    u8 unk59C[0x4];
    void *bikeTexture[2][8]; /* 0x5A0 */
    void *riderTexture[2][8]; /* 0x5E0 */
    void *monsterTexture[2][32]; /* 0x620 */
    void *raceGuiTexture; /* 0x720 */
    u8 unk724[0x4];
    u8 lightStage; /* 0x728 */
    u8 solidVersion; /* 0x729 */
    u8 unk72A[0x2];
    s32 gameMode; /* 0x72C */
    u8 unk730[0x4];
    s32 stageNo; /* 0x734 */
    s32 racerCount; /* 0x738 */
    s32 viewCount; /* 0x73C */
    s32 bikeId[8]; /* 0x740 */
    s32 riderId[8]; /* 0x760 */
    u8 unk780[0x40];
    s32 maxMonsterSize[2]; /* 0x7C0 */
} RaceResource; /* size not known, at least 0x7C8 */

/* 0x41C or a little more */
typedef struct RaceManager {
    RaceSetup *setup; /* 0x0 */
    RaceResource *res; /* 0x4 */
    void *racers[8]; /* 0x8 Racer */
    Stage *stage; /* 0x28 */
    RaceRanking *ranking; /* 0x2C */
    void *cameras[4]; /* 0x30 */
    ReplayRecorder *recorder; /* 0x40 */
    void *shots; /* 0x44 50 of 0x140 bytes */
    void *voice; /* 0x48 RaceVoice */
    RaceCollision *collision; /* 0x4C */
    RaceHud *hud; /* 0x50 */
    void *aiDifficulty; /* 0x54 */
    G3dResource *resource58; /* 0x58 */
    G3dResource *resource5C; /* 0x5C */
    void *introModel; /* 0x60 */
    void *introAnim; /* 0x64 */
    u8 unk68[0x8];
    RaceVec3 cameraPos; /* 0x70 */
    RaceVec3 cameraTarget; /* 0x7C */
    s16 introAnimNo; /* 0x88 */
    u8 unk8A[0x6];
    f32 introAnimLength; /* 0x90 */
    f32 introMtx[3][4]; /* 0x94 */
    s32 serial; /* 0xC4 */
    s32 state; /* 0xC8 1 stage intro, 2 VS intro, 3 start camera, 5 countdown, 6 race, 7 pause, 0xB step cleared, 0xE fade out, 0xF finish */
    s32 nextState; /* 0xCC */
    s32 stateBeforePause; /* 0xD0 */
    s32 introStep; /* 0xD4 */
    u8 unkD8[0x4];
    s32 racerCount; /* 0xDC */
    s32 cameraCount; /* 0xE0 */
    s32 timer; /* 0xE4 */
    u8 unkE8[0x4];
    s32 humanCount; /* 0xEC */
    u8 unkF0[0xC];
    u8 replayMode; /* 0xFC */
    u8 unkFD[0x3];
    s32 tutorialStep; /* 0x100 */
    s32 result; /* 0x104 */
    u8 unk108[0x8];
    void *debugCamera; /* 0x110 */
    u8 unk114[0x4];
    void *bgmHandle; /* 0x118 */
    u8 unk11C[0x24];
    s32 bestLapTime; /* 0x140 */
    s32 bestTotalTime; /* 0x144 */
    s32 newRecord; /* 0x148 */
    u32 hudFlagsA[8]; /* 0x14C */
    u32 hudFlagsB[8]; /* 0x16C */
    s32 hudSetCard[8][3]; /* 0x18C */
    s32 hudHand[8][6]; /* 0x1EC */
    s32 hudValue[8]; /* 0x2AC */
    s32 fadeType; /* 0x2CC */
    u8 fading; /* 0x2D0 */
    u8 unk2D1[0x3];
    s32 fadeLength; /* 0x2D4 */
    s32 fadeFrame; /* 0x2D8 */
    u8 unk2DC[0x2];
    u8 darkenActive[4]; /* 0x2DE */
    u8 darkenKind[4]; /* 0x2E2 */
    u8 unk2E6[0x2];
    s32 darkenTimer[4]; /* 0x2E8 */
    u8 unk2F8[0x4];
    s16 points[8]; /* 0x2FC */
    u8 unk30C[0xF8];
    s32 replayCameraTarget; /* 0x404 */
    u8 unk408[0x10];
    u8 voiceEnabled; /* 0x418 */
} RaceManager; /* size not known, at least 0x419 */

typedef struct CRaceCameraBase {
    void **vtable; /* 0x0 */
    Stage *stage; /* 0x4 */
    void *racer; /* 0x8 Racer */
    RaceVec3 pos; /* 0xC */
    RaceVec3 target; /* 0x18 */
    RaceVec3 up; /* 0x24 */
    f32 fov; /* 0x30 */
    f32 roll; /* 0x34 */
    u8 projectionFlag; /* 0x38 */
    u8 unk39[0x3];
    s32 areaNo; /* 0x3C -1 unknown */
    f32 areaRate; /* 0x40 */
    u8 areaFlag; /* 0x44 */
    u8 unk45[0x1];
    u8 useRacerForArea; /* 0x46 */
    u8 unk47[0x1];
} CRaceCameraBase; /* size 0x48 */

typedef struct SaveDataManager {
    u8 workArea[0xC8]; /* 0x0 not read by this file */
    void *tplPalette; /* 0xC8 */
    void *tplDescriptor; /* 0xCC */
    s32 job; /* 0xD0 1 save, 2 load, 3 create, 4 delete, 5 check banner, 6 write banner, 7 done, 8 error, 9 wait for banner */
    s32 step; /* 0xD4 */
    void *data; /* 0xD8 */
    s32 dataSize; /* 0xDC rounded up to 32 */
    u8 fileInfo[0x8C]; /* 0xE0 NANDFileInfo */
    void *selfForCallback; /* 0x16C start of the NANDCommandBlock, user data word */
    u8 unk170[0xB8];
    s32 status; /* 0x228 1 busy, 2 done, 3 to 8 error kinds */
    s32 statusAfterClose; /* 0x22C */
    s32 nandError; /* 0x230 */
    s32 storageResult; /* 0x234 1 waiting */
    u8 retried; /* 0x238 */
    u8 unk239[0x3];
    void *banner; /* 0x23C 0xF0A0 bytes */
    s32 bannerSize; /* 0x240 */
    void *bannerFile[2]; /* 0x244 */
    void *copyBuffer; /* 0x24C */
    s32 copyBufferSize; /* 0x250 0x4000 */
} SaveDataManager; /* size 0x254 */

/* one collected line; the first starts at FontMgr +8 */
typedef struct FontLine {
    f32 x; /* 0x0 */
    f32 y; /* 0x4 */
    f32 z; /* 0x8 */
    f32 unkC; /* 0xC always 1.0 */
    s32 color; /* 0x10 */
    s32 charCount; /* 0x14 */
    char text[0x200]; /* 0x18 */
    s32 fontKind; /* 0x218 */
} FontLine; /* size 0x21C */

/* leading part of the font manager (gFontMgr); the font slots behind it belong to race2.h */
typedef struct FontLines {
    s32 lineCount; /* 0x0 */
    s32 rubyCount; /* 0x4 */
    FontLine lines[256]; /* 0x8 */
    FontLine rubyLines[256]; /* 0x21C08 */
} FontLines; /* size not known, at least 0x43808 */

#endif
