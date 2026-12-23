/* game/race1/race_debug_camera__80065EA4.c: DebugCameraMove_Orbit. Belongs to game/race1/race_debug_camera.c, kept apart because its declarations differ from its neighbours'. */
/* 80065EA4 size 0x3E0 likely: rotates the camera around its target | live: not reached */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC_LIBRARY
#define WB_VEC3_REVERSED
#include "wb/vec_r3d.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
VEC3 Vec3_Normalize(VEC3 v);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
f32 Vec3_Length(VEC3 v);
void Mtx34_ctor(RaceMtx *mtx);
void Mtx34_dtor(RaceMtx *mtx, s32 mode);
void Mtx34_SetRotAxisRad(RaceMtx *mtx, const VEC3 *axis, f32 angle);
RaceMtx *Mtx34_MultAssign(RaceMtx *mtx, const RaceMtx *other);
VEC3 Mtx34_MultVec(const RaceMtx *mtx, const VEC3 *pos);

/* turns the camera around its target and changes the distance, which stays 2 or more */
void DebugCameraMove_Orbit(void *self, VEC3 *pos, VEC3 *target, f32 pitch, f32 yaw, f32 distance) {
    RaceMtx yawMtx;
    RaceMtx pitchMtx;
    VEC3 dir = Vec3_Normalize(*target - *pos);
    VEC3 up(0.0f, 1.0f, 0.0f);

    if (dir.y >= 0.9999f) {
        up = VEC3(0.0f, 0.0f, 1.0f);
    } else if (dir.y <= -0.9999f) {
        up = VEC3(0.0f, 0.0f, -1.0f);
    }
    VEC3 side = Vec3_Normalize(Vec3_Cross(dir, up));
    up = Vec3_Normalize(Vec3_Cross(dir, side));
    Mtx34_ctor(&yawMtx);
    Mtx34_ctor(&pitchMtx);
    Mtx34_SetRotAxisRad(&yawMtx, &up, yaw);
    Mtx34_SetRotAxisRad(&pitchMtx, &side, pitch);
    Mtx34_MultAssign(&yawMtx, &pitchMtx);
    VEC3 offset = *pos - *target;
    VEC3 turned = Mtx34_MultVec(&yawMtx, &offset);
    *pos = turned + *target;
    if (distance != 0.0f) {
        dir = Vec3_Normalize(*pos - *target);
        up = *target - *pos;
        f32 length = Vec3_Length(up);
        length += distance;
        if (length < 2.0f) {
            length = 2.0f;
        }
        *pos = dir * length + *target;
    }
    Mtx34_dtor(&pitchMtx, -1);
    Mtx34_dtor(&yawMtx, -1);
}
}
#pragma cplusplus reset
