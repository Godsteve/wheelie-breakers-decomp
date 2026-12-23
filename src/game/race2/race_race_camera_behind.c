/* game/race2/race_race_camera_behind.c  0x800978DC-0x800979A4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *CRaceCameraBase_ctor(RaceCamera *self);
void CRaceCameraBehind_SetParam(void *arg0, f32 farg0, f32 farg1, f32 farg2);
RaceCamera *CRaceCameraBehind_ctor(RaceCamera *self);
s32 CRaceCameraBehind_dtor(s32 arg0, s32 arg1);
extern void *CRaceCameraBehind_vtable[];
void Mtx34_ctor(void *mtx);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 dtor_80071B88(s32 arg0, s32 arg1);

/* 800978DC size 0x4C proven: installs vtable of RTTI CRaceCameraBehind */
/* Constructor of the camera that follows the racer from behind. */
RaceCamera *CRaceCameraBehind_ctor(RaceCamera *self) {
    CRaceCameraBase_ctor(self);
    self->vtable = CRaceCameraBehind_vtable;
    Mtx34_ctor(self->mtx);
    M2C_FIELD(self, s32 *, 0xB8) = 0;
    return self;
}

/* 80097928 size 0x68 proven: CRaceCameraBehind vtable */
s32 CRaceCameraBehind_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        Mtx34_dtor(arg0 + 0x48, -1);
        dtor_80071B88(arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 80097990 size 0x14 tested: stores height, distance, angle | live: stored values are height, distance and angle: written, the camera moves so */
void CRaceCameraBehind_SetParam(void *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 0x78) = farg0;
    M2C_FIELD(arg0, f32 *, 0x7C) = farg1;
    M2C_FIELD(arg0, f32 *, 0x80) = farg2;
    M2C_FIELD(arg0, f32 *, 0x84) = farg2;
}
