/* game/race2/race_race_camera_round__80098C20.c: CRaceCameraRound_Update. Belongs to game/race2/race_race_camera_round.c, kept apart because its declarations differ from its neighbours'. */
/* 80098C20 size 0x328 proven: CRaceCameraRound vtable; circles the target, distance and angles moved by pad 0 */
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
    u8 unk0[0x308];
    f32 yaw; /* 0x308 radians */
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
extern void *g_padManager;
s32 Pad_IsHoldRaw(void *pads, s32 pad, u32 button);
f32 Pad_GetStickX(void *pads, s32 pad);
f32 Pad_GetStickY(void *pads, s32 pad);
void Mtx34_SetRotXYZRadV(Mtx34 *self, const VEC3 &radians);
void Mtx34_RotateX(Mtx34 *self, f32 radians);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *v);

/* CRaceCameraRound */
struct CameraRound {
    void **vtable; /* 0x0 */
    void *race; /* 0x4 */
    RacerView *racer; /* 0x8 */
    VEC3 pos; /* 0xC */
    VEC3 lookAt; /* 0x18 */
    u8 unk24[0x24];
    Mtx34 mtx; /* 0x48 */
    f32 distance; /* 0x78 */
    f32 angleY; /* 0x7C */
    f32 angleX; /* 0x80 */
    VEC3 offset; /* 0x84 */
};

/* Debug camera that turns round the racer. Nunchuk Z (0x2000) moves nearer, C (0x4000) moves away, the stick
 * turns. The cross moves the point looked at: left/right in x, up/down in z, or in y while B (0x400) is held. */
void CRaceCameraRound_Update(CameraRound *self) {
    VEC3 racerPos = self->racer->pos;
    f32 yaw = self->racer->yaw;
    void *pads = g_padManager;

    if (Pad_IsHoldRaw(pads, 0, 0x2000)) {
        self->distance -= 0.1f;
        if (self->distance < 0.1f) {
            self->distance = 0.1f;
        }
    } else if (Pad_IsHoldRaw(pads, 0, 0x4000)) {
        self->distance += 0.1f;
    }
    f32 stickX = Pad_GetStickX(pads, 0) / 50.0f;
    f32 stickY = Pad_GetStickY(pads, 0) / 50.0f;
    self->angleY += stickX;
    self->angleX += stickY;
    if (Pad_IsHoldRaw(pads, 0, 8)) {
        if (Pad_IsHoldRaw(pads, 0, 0x400)) {
            self->offset.y += 0.1f;
        } else {
            self->offset.z += 0.1f;
        }
    } else if (Pad_IsHoldRaw(pads, 0, 4)) {
        if (Pad_IsHoldRaw(pads, 0, 0x400)) {
            self->offset.y -= 0.1f;
        } else {
            self->offset.z -= 0.1f;
        }
    } else if (Pad_IsHoldRaw(pads, 0, 1)) {
        self->offset.x -= 0.1f;
    } else if (Pad_IsHoldRaw(pads, 0, 2)) {
        self->offset.x += 0.1f;
    }

    Mtx34 mtx;
    Mtx34_ctor(&mtx);
    Mtx34_SetRotXYZRadV(&mtx, VEC3(0.0f, yaw, 0.0f));
    self->lookAt = racerPos + Mtx34_MultVec(&mtx, &self->offset);
    f32 angleY = self->angleY + yaw;
    Mtx34_SetRotXYZRadV(&mtx, VEC3(0.0f, angleY, 0.0f));
    Mtx34_RotateX(&mtx, self->angleX);
    Mtx34_Translate(&mtx, VEC3(0.0f, 0.0f, -self->distance));
    self->pos = Mtx34_GetTrans(&mtx) + self->lookAt;
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
