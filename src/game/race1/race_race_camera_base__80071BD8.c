/* game/race1/race_race_camera_base__80071BD8.c: CRaceCameraBase_Reset. Belongs to game/race1/race_race_camera_base.c, kept apart because its declarations differ from its neighbours'. */
/* 80071BD8 size 0x50 likely: same values as the constructor | live: ran only where expected */
#include "wb/race1.h"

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

/* Sets the common part of a race camera back to its start values. */
void CRaceCameraBase_Reset(CameraBase *self) {
    RaceVec3 up;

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
}
