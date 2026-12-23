/* game/race1/race_bike_wheel__800655BC.c: BikeWheel_GetGroundRay. Belongs to game/race1/race_bike_wheel.c, kept apart because its declarations differ from its neighbours'. */
/* 800655BC size 0x16C likely: start and end point for the ground hit ray | live: ran only where expected */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3d.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
struct BikeWheelRay {
    f32 radius; /* 0x00 */
    u8 unk4[0x44];
    VEC3 contactPos; /* 0x48 */
    u8 unk54[0xC];
    VEC3 up; /* 0x60 */
    u8 unk6C[0x2C];
    f32 unk98; /* 0x98 */
};
struct GroundRay {
    VEC3 start; /* 0x00 */
    VEC3 end; /* 0x0C */
};
VEC3 Vec3_Normalize(VEC3 v);
VEC3 Mtx34_MultVec(const RaceMtx *mtx, const VEC3 *pos);

/* the test line through the wheel, from above the ground contact downwards */
void BikeWheel_GetGroundRay(BikeWheelRay *self, const RaceMtx *mtx, GroundRay *ray) {
    VEC3 up = self->up;

    up = Vec3_Normalize(up);
    ray->start = Mtx34_MultVec(mtx, &self->contactPos) + up * self->radius * 10.0f;
    ray->end = ray->start - up * self->unk98 * 10.0f;
}
}
#pragma cplusplus reset
