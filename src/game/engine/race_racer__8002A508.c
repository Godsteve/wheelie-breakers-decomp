/* game/engine/race_racer__8002A508.c: Racer_GetEffectCenterMtx. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002A508 size 0xD0 likely: position plus 2C4, yaw only | live: ran only where expected */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3a.h"
extern "C" {
struct RacerFollowView {
    u8 unk0[0x2C4];
    VEC3 cameraOffset; /* 0x2C4 */
    f32 cameraDistance; /* 0x2D0 */
    u8 unk2D4[0x38];
    CMtx34 mtx; /* 0x30C */
};

VEC3 Mtx34_GetTrans(const CMtx34 *self);
void Mtx34_SetTrans(CMtx34 *self, const VEC3 &pos);
void Mtx34_RotateY(CMtx34 *self, f32 angle);
void Mtx34_Translate(CMtx34 *self, const VEC3 &offset);
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);

static inline f32 Atan2Rad(f32 y, f32 x) {
    f32 angle = 0.024543693f * Atan2FIdx__Q24nw4r4mathFff(y, x);

    return angle;
}

/* matrix for a card effect at the racer: cameraDistance (+0x2D0) away from the bike's position plus cameraOffset (+0x2C4), turned by angle
   around it; angle 0 is in front of the racer */
void Racer_GetEffectCenterMtx(RacerFollowView *self, CMtx34 *out, f32 angle) {
    f32 z = self->mtx.m[2][2];
    f32 x = self->mtx.m[0][2];
    f32 heading = 3.1415927f + Atan2Rad(x, z);

    angle += heading;
    Mtx34_SetTrans(out, Mtx34_GetTrans(&self->mtx) + self->cameraOffset);
    Mtx34_RotateY(out, angle);
    Mtx34_Translate(out, VEC3(0.0f, 0.0f, -self->cameraDistance));
}
}
#pragma cplusplus reset
