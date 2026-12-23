/* game/menu/race_race_camera_course_part2.c  0x8012250C-0x8012251C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CRaceCameraCourse_Init(void *arg0);
void CRaceCameraCourse_Update(void);
M2C_UNK CRaceCameraCourse_UpdateMain();

/* 8012250C size 0xC proven: vtable slot +08 of RTTI class CRaceCameraCourse */
void CRaceCameraCourse_Init(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x48) = -1.0f;
}

/* 80122518 size 0x4 proven: vtable slot +0c of RTTI class CRaceCameraCourse */
void CRaceCameraCourse_Update(void) {
    CRaceCameraCourse_UpdateMain();
}
