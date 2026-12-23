/* game/engine/race_racer__8002FF48.c: Racer_UpdateEffects. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002FF48 size 0x74C proven: moves and updates its effects */
#include "wb/engine.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3b.h"
extern "C" {
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
VEC3 Mtx34_GetAxisX(const MTX34 *mtx);
VEC3 Mtx34_GetAxisY(const MTX34 *mtx);
VEC3 Mtx34_GetAxisZ(const MTX34 *mtx);
void Mtx34_SetTransColumn(MTX34 *mtx, const VEC3 *trans);
void Mtx34_dtor(MTX34 *mtx, s16 inCharge);
void Mtx34_FromQuat(MTX34 *out, const QUAT *quat);
void Quat_ctor(QUAT *self);
void Quat_Mult(QUAT *out, const QUAT *a, const QUAT *b);
void Quat_Scale(QUAT *self, f32 scale);
void Quat_Set(QUAT *self, f32 x, f32 y, f32 z, f32 w);
void dtor_8001EDEC(QUAT *self, s16 inCharge); /* Quat_dtor */

struct Effect;
void Mtx34_ctor(MTX34 *self);
void Mtx34_SetScale(MTX34 *self, const VEC3 *scale);
void Mtx34_Translate(MTX34 *self, const VEC3 *offset);
MTX34 *Mtx34_MultAssign(MTX34 *self, const MTX34 *other);
VEC3 Mtx34_GetTrans(const MTX34 *self);
VEC3 Mtx34_MultVec(const MTX34 *self, VEC3 v);
void Effect_SetScale(Effect *self, VEC3 scale);
void Effect_SetPos(Effect *self, VEC3 pos);
void Effect_SetRot(Effect *self, VEC3 rot);
void Effect_SetMtx(Effect *self, const MTX34 *mtx);
void Effect_Update(Effect *self);

struct BikeParam {
    u8 unk0[0xC];
    VEC3 chassisOffset; /* 0x0C */
    u8 unk18[0x20];
    s16 wheelType; /* 0x38 */
    u8 unk3A[0x6];
    s32 exhaustType;     /* 0x40, 1 and 2: the flames are fixed to the bike */
    VEC3 exhaustPos[8];  /* 0x44 */
    f32 exhaustScale;    /* 0xA4 */
};
struct BikeWheel {
    u8 unk0[0x4];
    VEC3 pos; /* 0x04 */
    u8 unk10[0x68];
    VEC3 side; /* 0x78 */
};

/* the part of Racer used for the effects of the bike */
struct EffectRacer {
    u8 unk0[0x18C];
    MTX34 wheelMtx[5]; /* 0x18C */
    u8 unk27C[0];
    s16 tireEffectType[3]; /* 0x27C */
    Effect *tireEffects[3]; /* 0x284 */
    u8 unk290[0xC];
    Effect *exhaustEffects[7]; /* 0x29C */
    u8 unk2B8[0x50];
    f32 heading;     /* 0x308, radians */
    MTX34 groundMtx; /* 0x30C */
    u8 unk33C[0x90];
    MTX34 chassisMtx; /* 0x3CC */
    u8 unk3FC[0x54];
    VEC3 groundNormal; /* 0x450 */
    u8 unk45C[0x70];
    BikeParam *bikeParam; /* 0x4CC */
    u8 unk4D0[0x8];
    BikeWheel *wheels[2]; /* 0x4D8 */
    u8 unk4E0[0x28];
    u32 flags; /* 0x508 */
};

/* moves the tyre effects (smoke and sparks) and the boost flames with the bike */
void Racer_UpdateEffects(EffectRacer *self) {
    for (s32 i = 0; i < 3; i++) {
        if (self->tireEffects[i] != NULL) {
            VEC3 pos;
            f32 angle = self->heading;
            f32 scale = 0.1f;
            switch (self->tireEffectType[i]) {
            case 1:
                pos = Mtx34_GetTrans(&self->groundMtx) * 10.0f + self->groundNormal * 0.5f;
                break;
            case 2:
            case 3: {
                s32 wheel = i - 1;
                if (wheel < 0) {
                    wheel = 1;
                }
                if (self->bikeParam->wheelType == 0 || self->bikeParam->wheelType == 3) {
                    pos = Mtx34_GetTrans(&self->wheelMtx[wheel]) * 10.0f + self->groundNormal * 0.5f;
                } else if (self->bikeParam->wheelType == 1) {
                    pos = Mtx34_GetTrans(&self->groundMtx) + self->bikeParam->chassisOffset * -1.0f + self->groundNormal * 0.05f;
                    pos *= 5.0f;
                    scale = 0.2f;
                } else if (wheel == 0) {
                    pos = Mtx34_GetTrans(&self->wheelMtx[0]) * 10.0f + self->groundNormal * 0.5f;
                } else if (wheel == 1) {
                    pos = Mtx34_GetTrans(&self->wheelMtx[3]) * 10.0f + self->groundNormal * 0.5f;
                } else {
                    pos = Mtx34_GetTrans(&self->wheelMtx[4]) * 10.0f + self->groundNormal * 0.5f;
                }
                if (i > 0) {
                    VEC3 side = self->wheels[wheel]->side;
                    if (side.x < 0.0f) {
                        angle += 3.1415927f;
                    }
                } else {
                    angle += 1.5707964f;
                }
                break;
            }
            }
            Effect_SetScale(self->tireEffects[i], VEC3(scale, scale, scale));
            Effect_SetPos(self->tireEffects[i], pos);
            Effect_SetRot(self->tireEffects[i], VEC3(0.0f, angle, 0.0f));
            Effect_Update(self->tireEffects[i]);
        }
    }
    if (self->flags & 0x10000) {
        for (s32 i = 0; i < 7; i++) {
            if (self->exhaustEffects[i] != NULL) {
                if (self->bikeParam->exhaustType == 1 || self->bikeParam->exhaustType == 2) {
                    MTX34 mtx;
                    Mtx34_ctor(&mtx);
                    Mtx34_SetScale(&mtx, &VEC3(10.0f, 10.0f, 10.0f));
                    Mtx34_MultAssign(&mtx, &self->chassisMtx);
                    VEC3 offset = self->bikeParam->exhaustPos[i] * 10.0f;
                    Mtx34_Translate(&mtx, &offset);
                    f32 scale = 0.1f * self->bikeParam->exhaustScale;
                    Effect_SetScale(self->exhaustEffects[i], VEC3(scale, scale, scale));
                    Effect_SetMtx(self->exhaustEffects[i], &mtx);
                    Effect_Update(self->exhaustEffects[i]);
                    Mtx34_dtor(&mtx, -1);
                } else {
                    MTX34 mtx;
                    VEC3 pos = Mtx34_MultVec(&self->groundMtx, self->wheels[1]->pos) * 10.0f + self->groundNormal * 0.5f;
                    Mtx34_ctor(&mtx);
                    Mtx34_SetScale(&mtx, &VEC3(10.0f, 10.0f, 10.0f));
                    Mtx34_MultAssign(&mtx, &self->chassisMtx);
                    Mtx34_SetTransColumn(&mtx, &pos);
                    f32 scale = 0.1f * self->bikeParam->exhaustScale;
                    Effect_SetScale(self->exhaustEffects[i], VEC3(scale, scale, scale));
                    Effect_SetMtx(self->exhaustEffects[i], &mtx);
                    Effect_Update(self->exhaustEffects[i]);
                    Mtx34_dtor(&mtx, -1);
                }
            }
        }
    }
}
}
#pragma cplusplus reset
