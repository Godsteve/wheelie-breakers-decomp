/* game/race2/race_shot__8009C2DC.c: Shot_HomeToTarget. Belongs to game/race2/race_shot.c, kept apart because its declarations differ from its neighbours'. */
/* 8009C2DC size 0x37C likely: steers velocity to target racer, turn limited by table 802A6970 | live: ran only where expected */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3e.h"
extern "C" {
struct Mtx34 {
    Mtx34() {}
    f32 m[3][4];
};
struct RacerView {
    u8 unk0[0x42C];
    VEC3 pos; /* 0x42C */
};
struct ShotView {
    u8 unk0[0x14];
    ShotRecord *record; /* 0x14 */
    VEC3 pos; /* 0x18 */
    VEC3 vel; /* 0x24 */
    u8 unk30[0x98];
    s32 turnWait; /* 0xC8 */
    u8 unkCC[0x40];
    RacerView *target; /* 0x10C */
};
f64 acos(f64 x);
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s16 inCharge);
void Mtx34_Identity(Mtx34 *mtx);
void Mtx34_SetRotXYZRad(Mtx34 *mtx, f32 x, f32 y, f32 z);
VEC3 Mtx34_MultVec(Mtx34 *mtx, VEC3 *v);
extern f32 sShotTargetTurnRate[6];
extern s32 sShotTargetTurnInterval[6];

/* Turns a shot towards its target racer, at most by the turn rate of its homing level. */
void Shot_HomeToTarget(ShotView *self) {
    if (self->turnWait > 0) {
        self->turnWait--;
    } else if (self->target != NULL && !(self->record->homingLookAhead <= 0.0f)) {
        VEC3 toTarget;
        VEC3 targetDir;
        VEC3 side;
        VEC3 vel;
        VEC3 dir;
        VEC3 dist;
        VEC3 targetPos = self->target->pos;
        VEC3Sub(&dist, &targetPos, &self->pos);
        toTarget.x = dist.x;
        toTarget.y = 0.0f;
        toTarget.z = dist.z;
        f32 length = Vec3_Length(toTarget);
        if (!(length > self->record->range)) {
            Mtx34 rot;
            Mtx34_ctor(&rot);
            if (length < 0.0001f) {
                targetDir.x = targetDir.y = 0.0f;
                targetDir.z = 1.0f;
            } else {
                targetDir = Vec3_Normalize(toTarget);
            }
            vel = self->vel;
            vel.y = 0.0f;
            dir = Vec3_Normalize(vel);
            f32 dot = Vec3_Dot(dir, targetDir);
            if (dot > 1.0f) {
                dot = 1.0f;
            } else if (dot < -1.0f) {
                dot = -1.0f;
            }
            f32 angle = acos(dot);
            if (angle > sShotTargetTurnRate[self->record->homingLevel]) {
                angle = sShotTargetTurnRate[self->record->homingLevel];
            }
            side = Vec3_Cross(dir, VEC3(0.0f, 1.0f, 0.0f));
            if (Vec3_Dot(targetDir, side) >= 0.0f) {
                angle *= -1.0f;
            }
            Mtx34_Identity(&rot);
            Mtx34_SetRotXYZRad(&rot, 0.0f, angle, 0.0f);
            vel = Mtx34_MultVec(&rot, &vel);
            self->vel.x = vel.x;
            self->vel.z = vel.z;
            self->turnWait = sShotTargetTurnInterval[self->record->homingLevel];
            Mtx34_dtor(&rot, -1);
        }
    }
}
}
#pragma cplusplus reset
