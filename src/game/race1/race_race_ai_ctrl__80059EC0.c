/* game/race1/race_race_ai_ctrl__80059EC0.c: CRaceAICtrl_CheckStuck. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 80059EC0 size 0x134 tested: counts frames without movement | live: blocked bike: +0x15C to 75 then reverses; off: stays 0 */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"
typedef struct Racer Racer;
/* how strongly a computer player holds itself back, for one part of the race */
typedef struct AIDifficultyPhase {
    f32 unk0[2]; /* 0x0 */
    f32 speedLimit[4]; /* 0x8 by tier */
    s16 tierValue[4][3]; /* 0x18 */
} AIDifficultyPhase; /* size 0x30 */
typedef struct AIDifficultySet {
    s16 unk0; /* 0x0 */
    s16 unk2; /* 0x2 */
    s16 unk4; /* 0x4 */
    s16 unk6[3]; /* 0x6 */
    AIDifficultyPhase phases[1]; /* 0xC */
} AIDifficultySet; /* size not known */
/* CRaceAICtrl with the fields found so far */
typedef struct CRaceAICtrlEx {
    void **vtable; /* 0x0 */
    void *race; /* 0x4 RaceManager */
    void *racer; /* 0x8 Racer */
    Stage *stage; /* 0xC */
    StagePathCurve *path; /* 0x10 */
    StagePathCurve *outlineLeft; /* 0x14 */
    StagePathCurve *outlineRight; /* 0x18 */
    s32 lane; /* 0x1C */
    u8 autoDrive; /* 0x20 */
    u8 temporary; /* 0x21 */
    u8 unk22[0x2];
    f32 lanePos; /* 0x24 */
    f32 unk28; /* 0x28 */
    f32 ownRadius; /* 0x2C, radius of the own bike */
    f32 unk30; /* 0x30 */
    f32 steer; /* 0x34 */
    f32 steerPart[3]; /* 0x38 */
    f32 throttle; /* 0x44 */
    u8 brake; /* 0x48 */
    u8 unk49; /* 0x49 */
    u8 unk4A; /* 0x4A */
    u8 unk4B;
    VEC3 pos; /* 0x4C */
    VEC3 prevPos; /* 0x58 */
    VEC3 groundPos; /* 0x64 */
    f32 unk70[9]; /* 0x70 */
    VEC3 moveDir; /* 0x94 */
    VEC3 unkA0; /* 0xA0 */
    VEC3 facing; /* 0xAC */
    u8 unkB8[0xC];
    VEC3 lineDir; /* 0xC4 */
    u8 unkD0[0x18];
    VEC3 nextLineDir; /* 0xE8 */
    s32 segment; /* 0xF4 -1 unknown */
    f32 unkF8[3]; /* 0xF8 */
    f32 maxSpeed; /* 0x104 of the machine without help */
    f32 speed; /* 0x108 */
    f32 prevSpeed; /* 0x10C */
    f32 unk110; /* 0x110 */
    f32 unk114; /* 0x114 */
    f32 radius; /* 0x118 */
    f32 turnRate; /* 0x11C */
    f32 turnRatePerFrame; /* 0x120 */
    u8 unk124[0x14];
    f32 unk138; /* 0x138 */
    f32 unk13C; /* 0x13C */
    f32 unk140; /* 0x140 */
    f32 unk144; /* 0x144 */
    u8 unk148; /* 0x148 */
    u8 hadFieldMonster; /* 0x149 */
    u8 unk14A[0x2];
    f32 unk14C[3]; /* 0x14C */
    f32 stuckTime; /* 0x158 */
    f32 reverseTime; /* 0x15C */
    f32 unk160; /* 0x160 */
    void *racerByRank[8]; /* 0x164 Racer */
    s32 rank; /* 0x184 */
    f32 framesSinceCard; /* 0x188 */
    u8 cardUsed; /* 0x18C */
    u8 unk18D[0xB];
    void *aiCard; /* 0x198 AICardData */
    s32 racerNo; /* 0x19C */
    AIDifficultySet *difficultySet; /* 0x1A0 */
    s32 phase; /* 0x1A4 */
    s32 tier; /* 0x1A8 */
    f32 cardCooldown; /* 0x1AC */
} CRaceAICtrlEx; /* size not known, at least 0x1B0 */
extern "C" {
f32 Vec3_Length(VEC3 v);

static inline bool IsWaiting(CRaceAICtrlEx *self) {
    return self->unk160 >= 3.0f;
}

/* a bike that hardly moved for 60 frames backs up */
void CRaceAICtrl_CheckStuck(CRaceAICtrlEx *self) {
    if (!IsWaiting(self)) {
        s32 isStuck = 0;

        if (!self->brake) {
            VEC3 pos = self->pos;
            VEC3 prevPos = self->prevPos;
            pos.y = 0.0f;
            prevPos.y = 0.0f;
            if (Vec3_Length(pos - prevPos) < 0.1f) {
                isStuck = 1;
                self->stuckTime += 1.0f;
                if (self->stuckTime >= 60.0f) {
                    self->stuckTime = 0.0f;
                    self->reverseTime = 75.0f;
                    self->unk14C[0] = 0.0f;
                    self->unk14C[1] = 0.0f;
                    self->unk14C[2] = 0.0f;
                }
            }
        }
        if (!isStuck) {
            self->stuckTime = 0.0f;
        }
    }
}
}
#pragma cplusplus reset
