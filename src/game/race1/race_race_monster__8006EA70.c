/* game/race1/race_race_monster__8006EA70.c: RaceMonster_GetFrontPosition. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006EA70 size 0xF4 likely: point one radius in front of the monster | live: ran only where expected */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
struct MonsterView {
    u8 unk0[0x130];
    VEC3 center; /* 0x130 */
    f32 radius; /* 0x13C */
    RaceMtx mtx; /* 0x140 */
};
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);
VEC3 Mtx34_GetTrans(const RaceMtx *mtx);
void Mtx34_ctor(RaceMtx *mtx);
void Mtx34_dtor(RaceMtx *mtx, s32 mode);
void Mtx34_SetTrans(RaceMtx *mtx, const VEC3 *trans);
void Mtx34_RotateY(RaceMtx *mtx, f32 angle);
void Mtx34_Translate(RaceMtx *mtx, const VEC3 *offset);

static inline f32 Atan2Rad(f32 y, f32 x) {
    return 0.024543693f * Atan2FIdx__Q24nw4r4mathFff(y, x);
}
static inline f32 Mtx34_GetYaw(const RaceMtx *mtx) {
    return Atan2Rad(mtx->m[0][2], mtx->m[2][2]);
}
/* Returns a point on the edge of the monster, at the distance of its radius from the centre, on the side given
 * by its heading. */
VEC3 RaceMonster_GetFrontPosition(MonsterView *self) {
    /* Heading turned by half a circle. */
    f32 angle = 3.1415927f + Mtx34_GetYaw(&self->mtx);
    VEC3 center = Mtx34_GetTrans(&self->mtx) + self->center;
    RaceMtx mtx;
    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &center);
    Mtx34_RotateY(&mtx, angle);
    /* Go one radius along the turned z axis. */
    Mtx34_Translate(&mtx, &VEC3(0.0f, 0.0f, -self->radius));
    VEC3 result = Mtx34_GetTrans(&mtx);
    Mtx34_dtor(&mtx, -1);
    return result;
}
}
#pragma cplusplus reset
