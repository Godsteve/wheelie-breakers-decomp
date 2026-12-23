/* game/race2/race_racer_effect__8009E150.c: RacerEffect_CalcEffects. Belongs to game/race2/race_racer_effect.c, kept apart because its declarations differ from its neighbours'. */
/* 8009E150 size 0x22C proven: effect scale, position, yaw from matrix */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3e.h"
extern "C" {
struct Mtx34 {
    Mtx34() {}
    f32 m[3][4];
};
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s16 inCharge);
void Mtx34_Translate(Mtx34 *mtx, const VEC3 *offset);
VEC3 Mtx34_GetTrans(Mtx34 *mtx);
void Effect_SetScale(void *effect, VEC3 scale);
void Effect_SetPos(void *effect, VEC3 pos);
void Effect_SetRot(void *effect, VEC3 rot);
void Effect_Update(void *effect);
struct RacerEffectRecord {
    u8 unk0[2];
    s16 lastFrame; /* 0x2 */
    s16 seId; /* 0x4 */
    s16 seFrame; /* 0x6 */
    s16 effectId[2]; /* 0x8 -1 none */
    u8 unkC[4];
    s16 effectStart[2]; /* 0x10 */
    VEC3 effectOffset[2]; /* 0x14 */
    f32 effectScale[2]; /* 0x2C in tenths */
};

/* Puts the two particle effects at their place on the racer or bike. */
void RacerEffect_CalcEffects(RacerEffect *self, Mtx34 *racerMtx) {
    for (s32 i = 0; i < 2; i++) {
        if (self->effectOn[i] && self->effect[i] != NULL) {
            Mtx34 mtx = *racerMtx;
            Mtx34_Translate(&mtx, &((RacerEffectRecord *)self->record)->effectOffset[i]);
            f32 scale = 0.1f * ((RacerEffectRecord *)self->record)->effectScale[i];
            Effect_SetScale(self->effect[i], VEC3(scale, scale, scale));
            VEC3 pos = Mtx34_GetTrans(&mtx);
            pos /= scale;
            Effect_SetPos(self->effect[i], pos);
            Effect_SetRot(self->effect[i], VEC3(0.0f, Atan2Rad(mtx.m[0][2], mtx.m[2][2]), 0.0f));
            Effect_Update(self->effect[i]);
            Mtx34_dtor(&mtx, -1);
        }
    }
}
}
#pragma cplusplus reset
