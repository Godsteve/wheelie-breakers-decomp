/* game/race2/race_shot__8009A2B4.c: Shot_SetPosVel. Belongs to game/race2/race_shot.c, kept apart because its declarations differ from its neighbours'. */
/* 8009A2B4 size 0x178 proven: start position and velocity */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3e.h"
extern "C" {
struct Mtx34 {
    f32 m[3][4];
};
struct ShotView {
    u8 unk0[0x18];
    VEC3 pos; /* 0x18 */
    VEC3 vel; /* 0x24 */
    Mtx34 mtx; /* 0x30 position only */
    Mtx34 drawMtx; /* 0x60 position and yaw */
    u8 unk90[0x5C];
    f32 yaw; /* 0xEC */
};
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_RotateY(Mtx34 *mtx, f32 angle);

/* Sets position and velocity of a projectile and turns it into its flight direction. */
void Shot_SetPosVel(ShotView *self, VEC3 pos, VEC3 vel) {
    self->vel = vel;
    self->pos = pos;
    VEC3 dir = self->vel;
    /* Only the direction on the ground counts for the rotation. */
    dir.y = 0.0f;
    /* Flying straight up or down, or not at all: no direction. */
    if (0.0f == Vec3_Length(dir)) {
        self->yaw = 0.0f;
    } else {
        dir = Vec3_Normalize(dir);
        self->yaw = Atan2Rad(dir.x, dir.z);
    }
    Mtx34_SetTrans(&self->mtx, &self->pos);
    /* The rotation goes only into the matrix used for drawing. */
    self->drawMtx = self->mtx;
    Mtx34_RotateY(&self->drawMtx, self->yaw);
}
}
#pragma cplusplus reset
