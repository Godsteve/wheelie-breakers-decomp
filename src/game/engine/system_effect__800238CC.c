/* game/engine/system_effect__800238CC.c: Effect_SetMtx. Belongs to game/engine/system_effect.c, kept apart because its declarations differ from its neighbours'. */
/* 800238CC size 0x90 proven: matrix at 34, sets the use matrix flag */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct EffectView {
    void *instance; /* 0x00 */
    void *textures; /* 0x04 */
    s32 textureCount; /* 0x08 */
    u32 flags; /* 0x0C, bit 0: use mtx instead of pos, scale and rot */
    VEC3 pos; /* 0x10 */
    VEC3 scale; /* 0x1C */
    VEC3 rot; /* 0x28 */
    CMtx34 mtx; /* 0x34 */
};

/* Places the effect with a matrix. Flag 1 = use this matrix and not pos, rot and scale. */
void Effect_SetMtx(EffectView *self, const CMtx34 *mtx) {
    self->mtx = *mtx;
    self->flags |= 1;
}
}
#pragma cplusplus reset
