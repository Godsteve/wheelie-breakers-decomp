/* game/race2/race_race_camera_behind__800979A4.c: CRaceCameraBehind_Reset. Belongs to game/race2/race_race_camera_behind.c, kept apart because its declarations differ from its neighbours'. */
/* 800979A4 size 0x244 proven: CRaceCameraBehind vtable; snaps to target */
#include "wb/race2.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3e.h"
extern "C" {
struct Mtx34 {
    Mtx34() {}
    f32 m[3][4];
};
struct RacerView {
    u8 unk0[0x308];
    f32 yaw; /* 0x308 degrees */
    u8 unk30C[0x120];
    VEC3 pos; /* 0x42C */
};
/* CRaceCameraBehind */
struct CameraBehind {
    void **vtable; /* 0x0 */
    void *race; /* 0x4 */
    RacerView *racer; /* 0x8 */
    VEC3 pos; /* 0xC */
    VEC3 lookAt; /* 0x18 */
    u8 unk24[0x24];
    Mtx34 mtx; /* 0x48 */
    f32 height; /* 0x78 */
    f32 distance; /* 0x7C */
    f32 unk80; /* 0x80 */
    f32 pitch; /* 0x84 */
    VEC3 dir; /* 0x88 */
    VEC3 up; /* 0x94 */
    f32 unkA0; /* 0xA0 */
    f32 unkA4; /* 0xA4 */
    VEC3 prevDir; /* 0xA8 */
    u8 unkB4; /* 0xB4 */
    s32 unkB8; /* 0xB8 */
    u8 unkBC; /* 0xBC */
    u8 unkBD; /* 0xBD */
    u8 unkBE; /* 0xBE */
};
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s16 inCharge);
void Mtx34_Identity(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 &trans);
void Mtx34_Translate(Mtx34 *mtx, const VEC3 &offset);
void Mtx34_RotateXYZ(Mtx34 *mtx, const VEC3 &angle);
VEC3 Mtx34_GetTrans(Mtx34 *mtx);
VEC3 Mtx34_GetAxisY(Mtx34 *mtx);
VEC3 Mtx34_GetAxisZ(Mtx34 *mtx);
Mtx34 Racer_GetHeadingMtx(RacerView *self);
void CRaceCameraBase_Reset(CameraBehind *self);

/* Puts the camera at its place behind the racer at once. */
void CRaceCameraBehind_Reset(CameraBehind *self) {
    VEC3 racerPos = self->racer->pos;
    f32 yaw = self->racer->yaw;
    Mtx34 racerMtx = Racer_GetHeadingMtx(self->racer);

    Mtx34_Identity(&self->mtx);
    Mtx34_SetTrans(&self->mtx, racerPos + VEC3(0.0f, self->height, 0.0f));
    Mtx34_RotateXYZ(&self->mtx, VEC3(0.0f, yaw, 0.0f));
    Mtx34_RotateXYZ(&self->mtx, VEC3(self->pitch, 0.0f, 0.0f));
    Mtx34_Translate(&self->mtx, VEC3(0.0f, 0.0f, self->distance));
    self->pos = Mtx34_GetTrans(&self->mtx);
    self->lookAt = racerPos + Mtx34_GetAxisZ(&racerMtx) * 0.25f + VEC3(0.0f, self->height, 0.0f);
    self->dir = Mtx34_GetAxisZ(&racerMtx);
    self->prevDir = self->dir;
    self->up = Mtx34_GetAxisY(&racerMtx);
    self->unkA0 = self->unkA4 = 0.0f;
    self->unkB8 = 0;
    self->unkB4 = 1;
    self->unkBC = 0;
    self->unkBD = 0;
    self->unkBE = 1;
    CRaceCameraBase_Reset(self);
    Mtx34_dtor(&racerMtx, -1);
}
}
#pragma cplusplus reset
