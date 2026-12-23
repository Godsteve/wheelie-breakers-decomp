/* lib/libs/nw4r_g3d_g3d_camera.c  0x80235A78-0x80235AA8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void GetPosition__Q34nw4r3g3d6CameraCFPQ34nw4r4math4VEC3(void **arg0, void *arg1);

/* 80235A78 size 0x30 likely: CameraData fields, object order */
void GetPosition__Q34nw4r3g3d6CameraCFPQ34nw4r4math4VEC3(void **arg0, void *arg1) {
    void *temp_r3;

    if (arg1 != NULL) {
        temp_r3 = *arg0;
        if (temp_r3 != NULL) {
            M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x74);
            M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x78);
            M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x7C);
        }
    }
}
