/* game/engine/race_racer__80027394.c: Racer_SetStartPos. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 80027394 size 0x11C proven: vector 2F0 and angle 2FC */
#include "wb/engine.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct RacerStartParam {
    u8 unk0[0x1E4];
    f32 frontLength; /* 0x1E4 */
    u8 unk1E8[0x8];
    f32 rearLength; /* 0x1F0 */
};
struct RacerStartView {
    u8 unk0[0x2F0];
    VEC3 startPos; /* 0x2F0 */
    f32 startAngle; /* 0x2FC, radians */
    u8 unk300[0x8];
    f32 angleY; /* 0x308, radians */
    u8 unk30C[0x120];
    VEC3 pos; /* 0x42C */
    u8 unk438[0x40];
    f32 timeStep; /* 0x478 */
    u8 unk47C[0x4C];
    RacerStartParam *modelParam; /* 0x4C8 */
};
void Mtx34_ctor(MTX34 *self);
void Mtx34_dtor(MTX34 *self, s16 inCharge);
void Mtx34_SetRotXYZRad(MTX34 *self, f32 x, f32 y, f32 z);
VEC3 Mtx34_MultVec(const MTX34 *self, const VEC3 &v);

static inline void Copy(VEC3 *out, const VEC3 *in) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* places the racer behind the start position and a little above the ground */
void Racer_SetStartPos(RacerStartView *self, VEC3 pos, f32 angle) {
    MTX34 mtx;

    Mtx34_ctor(&mtx);
    Mtx34_SetRotXYZRad(&mtx, 0.0f, angle, 0.0f);
    VEC3 forward = Mtx34_MultVec(&mtx, VEC3(0.0f, 0.0f, 1.0f));
    f32 distance = self->modelParam->rearLength - self->modelParam->frontLength;
    pos -= forward * distance;
    pos.y += 0.15f;
    self->startAngle = angle;
    self->angleY = angle;
    Copy(&self->startPos, &pos);
    Copy(&self->pos, &self->startPos);
    self->timeStep = 0.016666668f;
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
