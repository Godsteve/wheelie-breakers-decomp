/* game/race1/race_race_ai_ctrl__8005574C.c: CRaceAICtrl_UpdateState. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 8005574C size 0x2A4 tested: caches position, speed and segment | live: off: cached positions +0x4C/+0x58/+0x64 stay at the old place while the bike moves 48 m; on: they follow */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* the fields of Racer that are used here */
typedef struct RacerMoveView {
    u8 unk0[0x42C];
    RaceVec3 pos; /* 0x42C */
    RaceVec3 velocity; /* 0x438 */
} RacerMoveView;
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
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
    u8 unk48; /* 0x48 */
    u8 unk49; /* 0x49 */
    u8 unk4A; /* 0x4A */
    u8 unk4B;
    RaceVec3 pos; /* 0x4C */
    RaceVec3 prevPos; /* 0x58 */
    RaceVec3 groundPos; /* 0x64 */
    f32 unk70[9]; /* 0x70 */
    RaceVec3 moveDir; /* 0x94 */
    RaceVec3 unkA0; /* 0xA0 */
    RaceVec3 facing; /* 0xAC */
    u8 unkB8[0x3C];
    s32 segment; /* 0xF4 -1 unknown */
    f32 unkF8[4]; /* 0xF8 */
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
    f32 unk158; /* 0x158 */
    f32 unk15C; /* 0x15C */
    f32 unk160; /* 0x160 */
    void *racerByRank[8]; /* 0x164 Racer */
    s32 rank; /* 0x184 */
    f32 framesSinceCard; /* 0x188 */
    u8 cardUsed; /* 0x18C */
    u8 unk18D[0xB];
    void *aiCard; /* 0x198 AICardData */
    s32 racerNo; /* 0x19C */
    void *difficultySet; /* 0x1A0 */
    s32 phase; /* 0x1A4 */
    s32 tier; /* 0x1A8 */
    f32 cardCooldown; /* 0x1AC */
} CRaceAICtrlEx; /* size not known, at least 0x1B0 */

f32 Vec3_Length(RaceVec3 *self);
void Vec3_Normalize(RaceVec3 *out, RaceVec3 *self);
f32 Racer_GetForwardSpeed(RacerMoveView *self);
f32 Racer_GetTurnRadius(RacerMoveView *self, f32 speed);
Mtx34f Racer_GetMatrix36C(RacerMoveView *self);
void Mtx34_GetAxisZ(RaceVec3 *out, Mtx34f *self);
void Mtx34_dtor(Mtx34f *self, s32 mode);

static inline RaceVec3 Racer_GetPos(RacerMoveView *self) {
    return self->pos;
}
static inline RaceVec3 Racer_GetVelocity(RacerMoveView *self) {
    return self->velocity;
}
static inline f32 LengthSq(const RaceVec3 *vec) {
    return vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
}

/* position, direction and turning circle of the own bike */
void CRaceAICtrl_UpdateState(CRaceAICtrlEx *self, RacerMoveView *racer) {
    Mtx34f mtx;
    RaceVec3 facing;
    RaceVec3 pos;
    RaceVec3 axis;
    RaceVec3 velocity;
    RaceVec3 result;
    RaceVec3 copy;
    RaceVec3 result2;
    RaceVec3 copy2;
    RaceVec3 speedVec;

    self->prevPos.x = self->pos.x;
    self->prevPos.y = self->pos.y;
    self->prevPos.z = self->pos.z;
    self->unkA0.x = self->moveDir.x;
    self->unkA0.y = self->moveDir.y;
    self->unkA0.z = self->moveDir.z;
    self->prevSpeed = self->speed;
    pos = Racer_GetPos(racer);
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
    self->groundPos.x = pos.x;
    self->groundPos.y = pos.y;
    self->groundPos.z = pos.z;
    self->groundPos.y = 0.0f;
    speedVec = racer->velocity;
    self->speed = Vec3_Length(&speedVec);
    self->unk114 = self->speed / 60.0f;
    self->unk110 = Racer_GetForwardSpeed(racer);
    self->radius = Racer_GetTurnRadius(racer, self->speed);
    self->turnRate = self->radius > 0.0f ? 360.0f * self->speed / (6.2831855f * self->radius) : 21600.0f;
    self->turnRatePerFrame = self->turnRate / 60.0f;
    if (self->turnRate > 360.0f) {
        self->turnRate = 360.0f;
    }
    if (self->turnRatePerFrame > 90.0f) {
        self->turnRatePerFrame = 90.0f;
    }
    mtx = Racer_GetMatrix36C(racer);
    Mtx34_GetAxisZ(&axis, &mtx);
    self->facing.x = axis.x;
    self->facing.y = axis.y;
    self->facing.z = axis.z;
    Mtx34_dtor(&mtx, -1);
    velocity = Racer_GetVelocity(racer);
    self->moveDir.x = velocity.x;
    self->moveDir.y = velocity.y;
    self->moveDir.z = velocity.z;
    self->moveDir.y = 0.0f;
    if (LengthSq(&self->moveDir) < 0.0001f) {
        facing = self->facing;
        facing.y = 0.0f;
        if (LengthSq(&facing) < 0.0001f) {
            self->moveDir.z = 1.0f;
            self->moveDir.x = self->moveDir.y = 0.0f;
        } else {
            copy = facing;
            Vec3_Normalize(&result, &copy);
            self->moveDir.x = result.x;
            self->moveDir.y = result.y;
            self->moveDir.z = result.z;
        }
    } else {
        copy2 = self->moveDir;
        Vec3_Normalize(&result2, &copy2);
        self->moveDir.x = result2.x;
        self->moveDir.y = result2.y;
        self->moveDir.z = result2.z;
    }
}
