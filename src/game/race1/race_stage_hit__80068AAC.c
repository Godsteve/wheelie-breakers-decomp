/* game/race1/race_stage_hit__80068AAC.c: HitNode_IntersectsSegment. Belongs to game/race1/race_stage_hit.c, kept apart because its declarations differ from its neighbours'. */
/* 80068AAC size 0x17C proven: separating axis test of segment and box */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3d.h"
extern "C" {
struct HitNodeBox {
    u8 unk0[0x2C];
    VEC3 center; /* 0x2C */
    VEC3 half; /* 0x38 */
};
/* tests a line segment against the box of the node (separating axes) */
s32 HitNode_IntersectsSegment(const HitNodeBox *self, const VEC3 *start, const VEC3 *end) {
    VEC3 mid = (*start + *end) * 0.5f;
    VEC3 dir = *end - mid;

    mid -= self->center;
    f32 absX = FAbs(dir.x);
    if (FAbs(mid.x) > self->half.x + absX) {
        return 0;
    }
    f32 absY = FAbs(dir.y);
    if (FAbs(mid.y) > self->half.y + absY) {
        return 0;
    }
    f32 absZ = FAbs(dir.z);
    if (FAbs(mid.z) > self->half.z + absZ) {
        return 0;
    }
    absX += 0.0001f;
    absY += 0.0001f;
    absZ += 0.0001f;
    if (FAbs(mid.y * dir.z - mid.z * dir.y) > self->half.y * absZ + self->half.z * absY) {
        return 0;
    }
    if (FAbs(mid.z * dir.x - mid.x * dir.z) > self->half.x * absZ + self->half.z * absX) {
        return 0;
    }
    return !(FAbs(mid.x * dir.y - mid.y * dir.x) > self->half.x * absY + self->half.y * absX);
}
}
#pragma cplusplus reset
