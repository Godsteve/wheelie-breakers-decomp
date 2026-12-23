/* game/race1/race_race_camera_base.c  0x80071B2C-0x80071BD8. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void CRaceCameraBase_SetRacer(CRaceCameraBase *self, s32 arg1);
void CRaceCameraBase_SetStage(CRaceCameraBase *self, s32 arg1);
void __dl__FPv(s32 arg0);
s32 dtor_80071B88(s32 arg0, s32 arg1);

/* 80071B2C size 0x5C proven: stores vtable 802683B0 whose RTTI name is CRaceCameraBase */
typedef struct CameraBase {
    /* 0x00 */ void **vtable;
    u8 unk4[0x20];
    /* 0x24 */ RaceVec3 up;
    u8 unk30[0x4];
    /* 0x34 */ f32 roll;
    /* 0x38 */ u8 unk38;
    /* 0x3C */ s32 areaNo;
    /* 0x40 */ f32 areaTime;
    u8 unk44[0x2];
    /* 0x46 */ u8 unk46;
} CameraBase;
extern void *CRaceCameraBase_vtable[];

/* Constructor shared by all race cameras: no area yet, y axis as up direction, no roll. */
CameraBase *CRaceCameraBase_ctor(CameraBase *self) {
    RaceVec3 up;

    self->vtable = CRaceCameraBase_vtable;
    self->areaNo = -1;
    self->areaTime = -1.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    self->up.x = up.x;
    self->up.y = up.y;
    self->up.z = up.z;
    self->roll = 0.0f;
    self->unk38 = 1;
    self->unk46 = 0;
    return self;
}

/* 80071B88 size 0x40 proven: deletes itself; called by the destructors of the camera classes */
s32 dtor_80071B88(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 80071BC8 size 0x8 tested: stores +8, later read as racer | live: the field it stores (+8), written: camera follows the other bike */
void CRaceCameraBase_SetRacer(CRaceCameraBase *self, s32 arg1) {
    self->racer = (void *) arg1;
}

/* 80071BD0 size 0x8 likely: stores +4, later passed to Stage_UpdateVisibleAreas | live: ran only where expected */
void CRaceCameraBase_SetStage(CRaceCameraBase *self, s32 arg1) {
    self->stage = (Stage *) arg1;
}
