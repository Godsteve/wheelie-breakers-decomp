/* game/menu/race_race_camera_course_part3.c  0x80122FEC-0x80123000. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void __sinit_race_camera_course(void);
extern f32 lbl_803B2090;
extern f32 lbl_803B2094;
extern f32 lbl_803B5458;

/* 80122FEC size 0x14 tested: static init of angle constants | live: one call from __init_cpp at boot, before main */
void __sinit_race_camera_course(void) {
    lbl_803B2090 = 0.0069813174f;
    lbl_803B2094 = lbl_803B5458;
}
