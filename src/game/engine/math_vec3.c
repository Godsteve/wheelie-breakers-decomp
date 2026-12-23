/* game/engine/math_vec3.c  0x80021A34-0x80021A44. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

M2C_UNK PSVECNormalize(s32, s32);
void Vec3_Normalize(s32 arg0, s32 arg1);

/* 80021A34 size 0x10 proven: VEC3Normalize wrapper */
void Vec3_Normalize(s32 arg0, s32 arg1) {
    PSVECNormalize(arg1, arg0);
}
