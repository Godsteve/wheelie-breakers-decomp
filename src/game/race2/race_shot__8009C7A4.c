/* game/race2/race_shot__8009C7A4.c: Shot_IsInCone. Belongs to game/race2/race_shot.c, kept apart because its declarations differ from its neighbours'. */
/* 8009C7A4 size 0x1A8 proven: distance < param+24 and dot > cos(param+20) */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3e.h"
extern "C" {
struct Mtx34 {
    Mtx34() {}
    f32 m[3][4];
};
struct RacerView {
    u8 unk0[0x42C];
    VEC3 pos; /* 0x42C */
};
struct ShotView {
    u8 unk0[0x14];
    ShotRecord *record; /* 0x14 */
    u8 unk18[0xE4];
    RacerView *owner; /* 0xFC */
};
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
Mtx34 Racer_GetMtx(RacerView *self);
VEC3 Mtx34_GetAxisZ(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s16 inCharge);

/* Is the racer in front of the shot's owner, within the range and the cone angle of the shot? */
s32 Shot_IsInCone(ShotView *self, RacerView *racer) {
    RacerView *owner = self->owner;
    VEC3 ownerPos = owner->pos;
    Mtx34 mtx = Racer_GetMtx(owner);
    VEC3 front = Mtx34_GetAxisZ(&mtx);
    Mtx34_dtor(&mtx, -1);
    VEC3 racerPos = racer->pos;
    VEC3 dir = racerPos - ownerPos;
    f32 length = Vec3_Length(dir);
    if (length < self->record->range && dir.y > -10.0f && dir.y < 10.0f) {
        VEC3 unit = Vec3_Normalize(dir);
        f32 dot = Vec3_Dot(unit, front);
        if (0.0f == length) {
            dot = 1.0f;
        }
        if (dot > CosRad(self->record->coneAngleDeg)) {
            return 1;
        }
    }
    return 0;
}
}
#pragma cplusplus reset
