/* game/race2/race_shot__8009B038.c: Shot_CalcEffect. Belongs to game/race2/race_shot.c, kept apart because its declarations differ from its neighbours'. */
/* 8009B038 size 0xEC proven: sets effect scale, position, yaw at +10 */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3e.h"
extern "C" {
void Effect_SetScale(void *effect, VEC3 scale);
void Effect_SetPos(void *effect, VEC3 pos);
void Effect_SetRot(void *effect, VEC3 rot);
void Effect_Update(void *effect);
struct ShotView {
    u8 unk0[0x10];
    void *effect; /* 0x10 */
    u8 unk14[4];
    VEC3 pos; /* 0x18 */
    u8 unk24[0x78];
    VEC3 effectScale; /* 0x9C */
    f32 effectScaleBase; /* 0xA8 */
    u8 unkAC[0x40];
    f32 yaw; /* 0xEC */
    u8 unkF0[0x20];
    u32 state; /* 0x110 */
};
/* Updates the effect of a projectile: size, position and direction. Nothing happens while bit 1 of the state is
 * set. */
void Shot_CalcEffect(ShotView *self) {
    if (!(self->state & 1) && self->effect != NULL) {
        Effect_SetScale(self->effect, self->effectScale);
        /* The effect is scaled as a whole, so its position has to be divided by the scale first. */
        VEC3 pos = self->pos / self->effectScaleBase;
        Effect_SetPos(self->effect, pos);
        Effect_SetRot(self->effect, VEC3(0.0f, self->yaw, 0.0f));
        Effect_Update(self->effect);
    }
}
}
#pragma cplusplus reset
