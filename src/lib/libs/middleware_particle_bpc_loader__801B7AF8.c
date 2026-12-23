/* lib/libs/middleware_particle_bpc_loader__801B7AF8.c: Bpc_LoadPatternTable. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B7AF8 size 0x148 likely: up to 0x40 {texture,u,v,w,h} */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

typedef struct BpcFilePattern { /* size 0x14 */
    /* 0x00 */ u32 texture;
    /* 0x04 */ f32 left;
    /* 0x08 */ f32 top;
    /* 0x0C */ f32 right;
    /* 0x10 */ f32 bottom;
} BpcFilePattern;

/* Reads the table of texture patterns: for each one a texture number and the rectangle inside the texture. The
 * entries go into the load state. Returns the position behind the table, or NULL when there are 64 or more. */
u32 *Bpc_LoadPatternTable(BpcLoadState *state, u32 *data) {
    s32 count = state->patternCount;
    s32 i;

    if (count >= BPC_PATTERN_MAX) {
        return NULL;
    }
    for (i = 0; i < count; i++) {
        BpcFilePattern *pattern = (BpcFilePattern *) data;

        state->textures[i] = Bpc_SwapSigned(pattern->texture);
        state->rects[i].x = Bpc_ReadF32(pattern->left);
        state->rects[i].y = Bpc_ReadF32(pattern->top);
        state->rects[i].z = Bpc_ReadF32(pattern->right);
        state->rects[i].w = Bpc_ReadF32(pattern->bottom);
        data = (u32 *) (pattern + 1);
    }
    return data;
}
