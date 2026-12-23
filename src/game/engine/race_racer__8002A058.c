/* game/engine/race_racer__8002A058.c: Racer_GetForwardSpeed. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002A058 size 0x164 proven: velocity on the forward axis */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct RacerMotionView {
    u8 unk0[0x36C];
    CMtx34 bodyMtx; /* 0x36C */
    u8 unk39C[0x9C];
    VEC3 velocity; /* 0x438 */
};

f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
VEC3 Mtx34_GetAxisZ(const CMtx34 *self);

/* speed multiplied by the cosine of the level angle between the movement and the direction of the bike; negative when it
   rolls backwards, 0 when it hardly moves along the ground */
f32 Racer_GetForwardSpeed(RacerMotionView *self) {
    f32 speed = Vec3_Length(self->velocity);
    VEC3 forward = Mtx34_GetAxisZ(&self->bodyMtx);

    forward.y = 0.0f;
    forward = Vec3_Normalize(forward);
    VEC3 direction = self->velocity;
    direction.y = 0.0f;
    if (direction.LenSq() < 0.0001f) {
        return 0.0f;
    }
    direction = Vec3_Normalize(direction);
    return speed * Vec3_Dot(forward, direction);
}
}
#pragma cplusplus reset
