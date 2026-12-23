/* game/race2/race_race_camera_round.c  0x80098B3C-0x80098C20. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void CRaceCameraRound_Reset(void);
s32 CRaceCameraRound_dtor(s32 arg0, s32 arg1);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 dtor_80071B88(s32 arg0, s32 arg1);

/* 80098B3C size 0x78 proven: installs vtable of RTTI CRaceCameraRound */
extern void *CRaceCameraRound_vtable[];
typedef struct CRaceCameraRound {
    void **vtable; /* 0x0 */
    u8 unk4[0x44];
    f32 mtx[3][4]; /* 0x48 */
    f32 distance; /* 0x78 */
    f32 angleX; /* 0x7C */
    f32 angleY; /* 0x80 */
    Vec3f offset; /* 0x84 */
} CRaceCameraRound;
void *CRaceCameraBase_ctor(void *self);
void CRaceCameraBase_Reset(void *self);
void Mtx34_ctor(void *mtx);

/* Constructor of the camera that can be turned around the racer (probably for debugging). It starts 10 units
 * away, without rotation. */
CRaceCameraRound *CRaceCameraRound_ctor(CRaceCameraRound *self) {
    Vec3f offset;

    CRaceCameraBase_ctor(self);
    self->vtable = CRaceCameraRound_vtable;
    Mtx34_ctor(self->mtx);
    self->distance = 10.0f;
    self->angleX = 0.0f;
    self->angleY = 0.0f;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    self->offset.x = offset.x;
    self->offset.y = offset.y;
    self->offset.z = offset.z;
    CRaceCameraBase_Reset(self);
    return self;
}

/* 80098BB4 size 0x68 proven: CRaceCameraRound vtable */
s32 CRaceCameraRound_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        Mtx34_dtor(arg0 + 0x48, -1);
        dtor_80071B88(arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 80098C1C size 0x4 likely: CRaceCameraRound vtable, empty | live: ran only where expected */
void CRaceCameraRound_Reset(void) {

}
