/* game/menu/race_race_camera_back.c  0x80124270-0x801243CC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CRaceCameraBack_SetEyeOffset(CRaceCameraBack *self, void *arg1, s32 arg2);
void CRaceCameraBack_SetTargetOffset(CRaceCameraBack *self, void *arg1, s32 arg2);
CRaceCameraBack *CRaceCameraBack_ctor(CRaceCameraBack *self);
s32 CRaceCameraBack_dtor(CRaceCameraBack *self, s32 arg1);
void CRaceCameraBase_ctor(void *arg0);
void __dl__FPv(s32 arg0);
extern void *__vt__CRaceCameraBack[];
s32 dtor_80071B88(s32 arg0, s32 arg1);

/* 80124270 size 0xBC proven: writes RTTI vtable lbl_8027FBC8 */
/* Sets up the back camera (mode 6). The eye is at z 1.1 and the target at z 0, so the camera probably stands in
 * front of the racer and looks back. There are two sets of eye and target places next to the racer, but both
 * hold the same values; the first one is used. */
CRaceCameraBack *CRaceCameraBack_ctor(CRaceCameraBack *self) {
    CRaceCameraBase_ctor(self);
    self->vtable = __vt__CRaceCameraBack;
    {
        Vec3f offset;

        offset.x = 0.35f;
        offset.y = 0.0f;
        offset.z = 1.1f;
        self->eyeOffset[0].x = offset.x;
        self->eyeOffset[0].y = offset.y;
        self->eyeOffset[0].z = offset.z;
    }
    {
        Vec3f offset;

        offset.x = 0.35f;
        offset.y = 0.0f;
        offset.z = 1.1f;
        self->eyeOffset[1].x = offset.x;
        self->eyeOffset[1].y = offset.y;
        self->eyeOffset[1].z = offset.z;
    }
    {
        Vec3f offset;

        offset.x = 0.2f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        self->targetOffset[0].x = offset.x;
        self->targetOffset[0].y = offset.y;
        self->targetOffset[0].z = offset.z;
    }
    {
        Vec3f offset;

        offset.x = 0.2f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        self->targetOffset[1].x = offset.x;
        self->targetOffset[1].y = offset.y;
        self->targetOffset[1].z = offset.z;
    }
    self->reset = 1;
    self->offsetIndex = 0;
    return self;
}

/* 8012432C size 0x58 proven: base dtor and delete */
s32 CRaceCameraBack_dtor(CRaceCameraBack *self, s32 arg1) {
    if (self != NULL) {
        dtor_80071B88((s32) self, 0);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}

/* 80124384 size 0x24 proven: +48[a2] */
void CRaceCameraBack_SetEyeOffset(CRaceCameraBack *self, void *arg1, s32 arg2) {
    self->eyeOffset[arg2].x = M2C_FIELD(arg1, f32 *, 0);
    self->eyeOffset[arg2].y = M2C_FIELD(arg1, f32 *, 4);
    self->eyeOffset[arg2].z = M2C_FIELD(arg1, f32 *, 8);
}

/* 801243A8 size 0x24 proven: +60[a2] */
void CRaceCameraBack_SetTargetOffset(CRaceCameraBack *self, void *arg1, s32 arg2) {
    self->targetOffset[arg2].x = M2C_FIELD(arg1, f32 *, 0);
    self->targetOffset[arg2].y = M2C_FIELD(arg1, f32 *, 4);
    self->targetOffset[arg2].z = M2C_FIELD(arg1, f32 *, 8);
}
