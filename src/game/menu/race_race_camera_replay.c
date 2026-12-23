/* game/menu/race_race_camera_replay.c  0x80112FB8-0x801130EC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CRaceCameraBase_ctor(void *arg0);
CRaceCameraReplay *CRaceCameraReplay_ctor(CRaceCameraReplay *self);
CRaceCameraReplay *CRaceCameraReplay_dtor(CRaceCameraReplay *self, s32 mode);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void Mtx34_ctor(void *mtx);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *__vt__CRaceCameraReplay[];
s32 dtor_80071B88(s32 arg0, s32 arg1);
void operator_delete_array(s32 arg0);

/* 80112FB8 size 0x68 proven: writes RTTI vtable lbl_80274ED8 */
/* Constructor of the replay camera. No course camera data is loaded yet; the random number generator is marked
 * as not set up (mtSeeded = 0). */
CRaceCameraReplay *CRaceCameraReplay_ctor(CRaceCameraReplay *self) {
    CRaceCameraBase_ctor(self);
    self->vtable = __vt__CRaceCameraReplay;
    Mtx34_ctor(&self->unk24_[0x24]);
    self->boxes = NULL;
    self->res = NULL;
    self->model = NULL;
    self->mtLeft = 1;
    self->mtSeeded = 0;
    self->unkA70 = 0;
    self->unk89 = 0;
    return self;
}

/* 80113020 size 0xCC proven: restores RTTI vtable, frees camera boxes */
/* Destructor of the replay camera: frees the camera boxes, the resource and the model of the course cameras,
 * then the base class. Frees the object too if mode is above 0. */
CRaceCameraReplay *CRaceCameraReplay_dtor(CRaceCameraReplay *self, s32 mode) {
    if (self != NULL) {
        self->vtable = __vt__CRaceCameraReplay;
        if (self->boxes != NULL) {
            if (self->boxes != NULL) {
                /* the array starts 0x10 bytes earlier with its header */
                operator_delete_array((u8 *)self->boxes - 0x10); /* array header */
            }
            self->boxes = NULL;
        }
        /* camera data of the course */
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (self->model != NULL) {
            Model_dtor(self->model, 1);
            self->model = NULL;
        }
        Mtx34_dtor(&self->unk24_[0x24], -1);
        dtor_80071B88(self, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
