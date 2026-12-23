/* game/race1/race_race_monster__8006ECFC.c: RaceMonster_UpdateMatrix. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006ECFC size 0x3F0 tested: follows the racer, faces its direction | live: off: monster stays behind the bike */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC_LIBRARY
#include "wb/vec_r3d.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
struct RacerVec {
    u8 unk0[0x42C];
    VEC3 pos; /* 0x42C */
    VEC3 speed; /* 0x438 */
};
struct MonsterVec {
    u8 unk0[0x2C];
    RacerVec *racer; /* 0x2C */
    u8 unk30[0xF4];
    VEC3 offset; /* 0x124, place beside the racer */
    u8 unk130[0x10];
    RaceMtx mtx; /* 0x140 */
    VEC3 pos; /* 0x170 */
    VEC3 speed; /* 0x17C */
    f32 dt; /* 0x188 */
};
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
VEC3 Mtx34_GetAxisZ(const RaceMtx *mtx);
VEC3 Mtx34_MultVec(const RaceMtx *mtx, const VEC3 *pos);
void Mtx34_SetTrans(RaceMtx *mtx, const VEC3 *trans);
void Mtx34_RotateY(RaceMtx *mtx, f32 angle);
void Mtx34_dtor(RaceMtx *mtx, s32 mode);
void Racer_GetMtx(RaceMtx *out, RacerVec *racer);
void Racer_GetMatrix3CC(RaceMtx *out, RacerVec *racer);
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);
f64 pow(f64 x, f64 y);

static inline f32 Atan2Rad(f32 y, f32 x) {
    return 0.024543693f * Atan2FIdx__Q24nw4r4mathFff(y, x);
}

/* follows the racer and faces the way the racer drives; paused skips the movement */
void RaceMonster_UpdateMatrix(MonsterVec *self, s32 paused) {
    RaceMtx racerMtx;

    if (paused == 0) {
        self->pos += self->speed * self->dt;
    }
    Racer_GetMtx(&racerMtx, self->racer);
    VEC3 racerPos = self->racer->pos;
    self->pos.y = racerPos.y;
    self->pos += self->offset;
    VEC3 axis = Mtx34_GetAxisZ(&racerMtx);
    VEC3 dir = racerPos + axis * 10.0f - self->pos;
    f32 angle;
    dir.y = 0.0f;
    if (Vec3_Length(dir) < 0.1f) {
        angle = Atan2Rad(racerMtx.m[0][2], racerMtx.m[2][2]);
    } else {
        angle = Atan2Rad(dir.x, dir.z);
    }
    VEC3 target = self->pos;
    Mtx34_SetTrans(&self->mtx, &target);
    Mtx34_RotateY(&self->mtx, angle);
    if (paused == 0) {
        RaceMtx bodyMtx;
        Racer_GetMatrix3CC(&bodyMtx, self->racer);
        target = Mtx34_MultVec(&bodyMtx, &VEC3(0.0f, 1.8f, 0.0f));
        target.y = racerPos.y;
        target += self->offset;
        VEC3 racerSpeed = self->racer->speed;
        VEC3 diff = target - self->pos;
        diff.y = 0.0f;
        f32 distance = Vec3_Length(diff);
        if (distance > 0.0f) {
            diff = Vec3_Normalize(diff);
            f32 power = pow(2.0f * distance, 2.0);
            self->speed += diff * power * self->dt * 15.0f;
        }
        diff = racerSpeed - self->speed;
        diff.y = 0.0f;
        self->speed += diff * self->dt * 5.0f;
        Mtx34_dtor(&bodyMtx, -1);
    }
    Mtx34_dtor(&racerMtx, -1);
}
}
#pragma cplusplus reset
