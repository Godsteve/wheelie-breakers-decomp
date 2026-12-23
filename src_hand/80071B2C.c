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
