/* game/race2/race_shot__8009CA24.c: Shot_CheckBoxHit. Belongs to game/race2/race_shot.c, kept apart because its declarations differ from its neighbours'. */
/* 8009CA24 size 0x530 proven: separating-axis test of shot box and racer box */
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
    u8 unk0[0x2D4];
    f32 hitRadius; /* 0x2D4 */
};
struct ShotView {
    u8 unk0[0x18];
    VEC3 pos; /* 0x18 */
    VEC3 vel; /* 0x24 */
    Mtx34 mtx; /* 0x30 */
    u8 unk60[0x6C];
    VEC3 boxHalf; /* 0xCC */
    VEC3 up; /* 0xD8 */
    f32 radius; /* 0xE4 speed, but the radius in the box test */
    u8 unkE8[0x3A];
    s16 hitSlot; /* 0x122 -1 until something was hit */
};
extern s16 lbl_803B12B4;

f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Mtx34_GetAxisX(Mtx34 *mtx);
VEC3 Mtx34_GetAxisY(Mtx34 *mtx);
VEC3 Mtx34_GetAxisZ(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s16 inCharge);
Mtx34 Racer_GetMtx(RacerView *self);
VEC3 Racer_GetParamOffsetPos(RacerView *self);
VEC3 Racer_GetBoxSize(RacerView *self);
void Racer_HalveSpeed(RacerView *self);

/* Separating axis test of the shot's box against the racer's box; a hit throws the racer back. */
void Shot_CheckBoxHit(ShotView *self, RacerView *racer) {
    VEC3 shotAxis[3];
    VEC3 racerPos = Racer_GetParamOffsetPos(racer);
    VEC3 diff = racerPos - self->pos;
    f32 radius = racer->hitRadius;
    s32 i;
    s32 j;

    if (Vec3_Length(diff) > radius + self->radius) {
        return;
    }
    shotAxis[0] = Mtx34_GetAxisX(&self->mtx);
    shotAxis[1] = Mtx34_GetAxisY(&self->mtx);
    shotAxis[2] = Mtx34_GetAxisZ(&self->mtx);
    Mtx34 racerMtx = Racer_GetMtx(racer);
    VEC3 racerAxis[3];
    f32 rot[3][3];
    f32 absRot[3][3];
    racerAxis[0] = Mtx34_GetAxisX(&racerMtx);
    racerAxis[1] = Mtx34_GetAxisY(&racerMtx);
    racerAxis[2] = Mtx34_GetAxisZ(&racerMtx);
    VEC3 racerHalf = Racer_GetBoxSize(racer);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            rot[i][j] = Vec3_Dot(shotAxis[i], racerAxis[j]);
        }
    }
    f32 offset[3];
    offset[0] = Vec3_Dot(diff, shotAxis[0]);
    offset[1] = Vec3_Dot(diff, shotAxis[1]);
    offset[2] = Vec3_Dot(diff, shotAxis[2]);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            absRot[i][j] = 0.00001f + FAbs(rot[i][j]);
        }
    }
    for (i = 0; i < 3; i++) {
        f32 shotSize = self->boxHalf.x;
        if (i == 1) {
            shotSize = self->boxHalf.y;
        } else if (i == 2) {
            shotSize = self->boxHalf.z;
        }
        f32 racerSize = racerHalf.x * absRot[i][0] + racerHalf.y * absRot[i][1] + racerHalf.z * absRot[i][2];
        if (FAbs(offset[i]) > shotSize + racerSize) {
            Mtx34_dtor(&racerMtx, -1);
            return;
        }
    }
    for (i = 0; i < 3; i++) {
        f32 shotSize = self->boxHalf.x * absRot[0][i] + self->boxHalf.y * absRot[1][i] + self->boxHalf.z * absRot[2][i];
        f32 racerSize = racerHalf.x;
        if (i == 1) {
            racerSize = racerHalf.y;
        } else if (i == 2) {
            racerSize = racerHalf.z;
        }
        if (FAbs(offset[0] * rot[0][i] + offset[1] * rot[1][i] + offset[2] * rot[2][i]) > shotSize + racerSize) {
            Mtx34_dtor(&racerMtx, -1);
            return;
        }
    }
    if (self->hitSlot < 0) {
        self->hitSlot = lbl_803B12B4;
        Racer_HalveSpeed(racer);
    }
    Mtx34_dtor(&racerMtx, -1);
}
}
#pragma cplusplus reset
