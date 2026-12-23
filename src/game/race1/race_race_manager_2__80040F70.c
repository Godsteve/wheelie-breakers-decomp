/* game/race1/race_race_manager_2__80040F70.c: RaceManager_FindRacerInCone. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80040F70 size 0x2A8 tested: nearest racer inside an angle and distance limit, height difference below 10 | live: racer 20 m ahead is found; 20 m behind or 5 ahead/30 aside is not */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 { f32 m[3][4]; };
struct RacerView {
    u8 unk0[0x42C];
    VEC3 pos; /* 0x42C */
};
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
f32 CosFIdx__Q24nw4r4mathFf(f32 idx);
void Racer_GetMtx(Mtx34 *out, RacerView *racer);
VEC3 Mtx34_GetAxisZ(const Mtx34 *mtx);
void *Mtx34_dtor(Mtx34 *mtx, s16 inCharge);
s32 Racer_CanBeTargeted(RacerView *racer);

static inline VEC3 Racer_GetPos(RacerView *racer) {
    return racer->pos;
}

/* nearest racer in front of racer racerNo, at most angle radians to the side, closer than maxDistance and lower than 10 units above */
RacerView *RaceManager_FindRacerInCone(RaceManager *self, s16 racerNo, f32 angle, f32 maxDistance) {
    RacerView *racer = (RacerView *)self->racers[racerNo];
    Mtx34 mtx;
    VEC3 pos = Racer_GetPos(racer);
    Racer_GetMtx(&mtx, racer);
    VEC3 forward = Mtx34_GetAxisZ(&mtx);
    forward.y = 0.0f;
    forward = Vec3_Normalize(forward);
    f32 minCos = CosFIdx__Q24nw4r4mathFf((256.0f / (2.0f * 3.1415927f)) * angle);
    f32 nearest = -1.0f;
    RacerView *target = NULL;
    for (s32 i = 0; i < self->racerCount; i++) {
        if (i != racerNo && Racer_CanBeTargeted((RacerView *)self->racers[i])) {
            VEC3 diff = Racer_GetPos((RacerView *)self->racers[i]) - pos;
            f32 height = diff.y;
            diff.y = 0.0f;
            f32 distance = Vec3_Length(diff);
            diff = Vec3_Normalize(diff);
            f32 cosAngle = Vec3_Dot(diff, forward);
            if (cosAngle >= minCos && distance < maxDistance && height < 10.0f) {
                if (nearest < 0.0f || nearest > distance) {
                    nearest = distance;
                    target = (RacerView *)self->racers[i];
                }
            }
        }
    }
    Mtx34_dtor(&mtx, -1);
    return target;
}
}
#pragma cplusplus reset
