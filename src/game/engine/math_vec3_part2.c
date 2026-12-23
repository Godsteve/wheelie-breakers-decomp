/* game/engine/math_vec3_part2.c  0x80021AF4-0x80021B08. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

M2C_UNK PSVECCrossProduct(s32, s32, s32);
void Vec3_Cross(s32 arg0, s32 arg1, s32 arg2);

/* 80021AF4 size 0x14 proven: cross product wrapper */
void Vec3_Cross(s32 arg0, s32 arg1, s32 arg2) {
    PSVECCrossProduct(arg1, arg2, arg0);
}
