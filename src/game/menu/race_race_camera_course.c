/* game/menu/race_race_camera_course.c  0x80122360-0x801223F4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CRaceCameraBase_ctor(void *arg0);
void **CRaceCameraCourse_ctor(void **self);
s32 CRaceCameraCourse_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *__vt__CRaceCameraCourse[];
s32 dtor_80071B88(s32 arg0, s32 arg1);

/* 80122360 size 0x3C proven: writes RTTI vtable lbl_8027F8A8 */
/* Sets up the course camera. */
void **CRaceCameraCourse_ctor(void **self) {
    CRaceCameraBase_ctor(self);
    *self = __vt__CRaceCameraCourse;
    return self;
}

/* 8012239C size 0x58 proven: base dtor and delete */
s32 CRaceCameraCourse_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        dtor_80071B88(arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
