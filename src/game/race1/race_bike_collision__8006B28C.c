/* game/race1/race_bike_collision__8006B28C.c: BikeCollider_FinishRays. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 8006B28C size 0x98 tested: scales the ray points back after the hit test | live: off: points stay scaled by 10 */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3d.h"
extern "C" {
struct BikeRay {
    VEC3 start; /* 0x00 */
    VEC3 end; /* 0x0C */
    u8 unk18[8];
    VEC3 hitPos; /* 0x20 */
    u8 unk2C[0x14];
    u8 isHit; /* 0x40 */
    u8 unk41[7];
}; /* size 0x48 */
struct BikeColliderRays {
    u8 unk0[0x4F0];
    s32 rayCount; /* 0x4F0 */
    BikeRay *rays; /* 0x4F4 */
    f32 scale; /* 0x4F8 */
};
/* Changes the rays back to the normal size after a test: start, end and hit position are divided by the scale. */
void BikeCollider_FinishRays(BikeColliderRays *self) {
    for (s32 i = 0; i < self->rayCount; i++) {
        BikeRay *ray = &self->rays[i];

        ray->start /= self->scale;
        ray->end /= self->scale;
        if (ray->isHit) {
            ray->hitPos /= self->scale;
        }
    }
}
}
#pragma cplusplus reset
