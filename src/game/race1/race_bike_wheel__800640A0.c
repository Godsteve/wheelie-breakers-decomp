/* game/race1/race_bike_wheel__800640A0.c: BikeWheel_CalcContactAxes. Belongs to game/race1/race_bike_wheel.c, kept apart because its declarations differ from its neighbours'. */
/* 800640A0 size 0x310 likely: forward and side axis on the ground normal | live: ran only where expected */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3d.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
static inline f32 LengthSq(const VEC3 &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}
VEC3 Vec3_Reject(const VEC3 *normal, const VEC3 *v);
VEC3 Vec3_Normalize(VEC3 v);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Mtx34_GetAxisX(const RaceMtx *mtx);
VEC3 Mtx34_GetAxisZ(const RaceMtx *mtx);

/* directions in the plane of the ground: along the slide and across it, then the z and x axis of the wheel */
void BikeWheel_CalcContactAxes(const VEC3 *up, const VEC3 *normal, const RaceMtx *mtx, VEC3 *slide, VEC3 *across, VEC3 *axisZ, VEC3 *axisX) {
    VEC3 side = Vec3_Reject(up, normal);

    if (0.0001f < LengthSq(side)) {
        *slide = Vec3_Normalize(side);
        *across = Vec3_Cross(*up, *slide);
        if (Vec3_Dot(Mtx34_GetAxisZ(mtx), side) < 0.0f) {
            *across *= -1.0f;
        }
    } else {
        *slide = side / 0.01f;
        *across = Vec3_Reject(up, &Mtx34_GetAxisX(mtx));
        *across = Vec3_Normalize(*across);
    }
    *axisZ = Vec3_Reject(up, &Mtx34_GetAxisZ(mtx));
    *axisZ = Vec3_Normalize(*axisZ);
    *axisX = Vec3_Reject(up, &Mtx34_GetAxisX(mtx));
    *axisX = Vec3_Normalize(*axisX);
}
}
#pragma cplusplus reset
