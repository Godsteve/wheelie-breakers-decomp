/* game/story/ai_aipriority__800AF808.c: AIPriority_IsInArea. Belongs to game/story/ai_aipriority.c, kept apart because its declarations differ from its neighbours'. */
/* 800AF808 size 0x254 tested: position in range test used by the geometry condition | live: gets position, direction and point; 0 or 1 changes the result of the shot condition for all cards */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3e.h"
extern "C" {
struct AIArea {
    u8 unk0[0x20];
    f32 angle; /* 0x20 half opening angle in radians */
    f32 distance; /* 0x24 */
};
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);

/* 1 when the point lies in the cone in front of or behind the position; height is ignored. */
s32 AIPriority_IsInArea(const AIArea *self, const VEC3 *pos, const VEC3 *dir, const VEC3 *point) {
    VEC3 diff;
    diff = *point - *pos;
    diff.y = 0.0f;
    f32 distance = Vec3_Length(diff);
    if (distance <= self->distance) {
        if (distance < 0.01f) {
            return 1;
        }
        VEC3 front = *dir;
        f32 cosine = CosRad(self->angle);
        front.y = 0.0f;
        if (front.x * front.x + front.y * front.y + front.z * front.z < 0.0001f) {
            front.z = 1.0f;
            front.x = front.y = 0.0f;
        } else {
            front = Vec3_Normalize(front);
        }
        diff = Vec3_Normalize(diff);
        if (Vec3_Dot(diff, front) >= cosine) {
            return 1;
        }
        front.z *= -1.0f;
        if (Vec3_Dot(diff, front) >= cosine) {
            return 1;
        }
    }
    return 0;
}
}
#pragma cplusplus reset
