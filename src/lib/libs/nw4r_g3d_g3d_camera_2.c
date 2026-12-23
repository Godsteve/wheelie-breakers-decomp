/* lib/libs/nw4r_g3d_g3d_camera_2.c  0x80235CC8-0x80235ECC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34(void **arg0, s32 arg1);
void GetViewport__Q34nw4r3g3d6CameraCFPfPfPfPfPfPf(void **arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6);
M2C_UNK PSMTXCopy(void *, s32);
void SetOrtho__Q34nw4r3g3d6CameraFffffff(void **arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
void SetPerspective__Q34nw4r3g3d6CameraFffff(void **arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void SetViewport__Q34nw4r3g3d6CameraFffff(void **arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
M2C_UNK UpdateCameraMtx__Q34nw4r3g3d6CameraCFv();

/* 80235CC8 size 0x38 exact match: projection type 0 */
void SetPerspective__Q34nw4r3g3d6CameraFffff(void **arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    void *temp_r3;

    temp_r3 = *arg0;
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
        M2C_FIELD(temp_r3, f32 *, 0xAC) = farg0;
        M2C_FIELD(temp_r3, f32 *, 0xB0) = farg1;
        M2C_FIELD(temp_r3, f32 *, 0xB4) = farg2;
        M2C_FIELD(temp_r3, f32 *, 0xB8) = farg3;
        M2C_FIELD(temp_r3, s32 *, 0x70) = (s32) ((M2C_FIELD(temp_r3, s32 *, 0x70) & 0xFFFFFF0F) | 0x20);
    }
}

/* 80235D00 size 0x40 exact match: projection type 1 */
void SetOrtho__Q34nw4r3g3d6CameraFffffff(void **arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    void *temp_r3;

    temp_r3 = *arg0;
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 1;
        M2C_FIELD(temp_r3, f32 *, 0xBC) = farg0;
        M2C_FIELD(temp_r3, f32 *, 0xC0) = farg1;
        M2C_FIELD(temp_r3, f32 *, 0xC4) = farg2;
        M2C_FIELD(temp_r3, f32 *, 0xC8) = farg3;
        M2C_FIELD(temp_r3, f32 *, 0xB4) = farg4;
        M2C_FIELD(temp_r3, f32 *, 0xB8) = farg5;
        M2C_FIELD(temp_r3, s32 *, 0x70) = (s32) ((M2C_FIELD(temp_r3, s32 *, 0x70) & 0xFFFFFF0F) | 0x40);
    }
}

/* 80235D40 size 0x20 likely: +0xF4 */
typedef struct CameraData {
    /* 0x00 */ u8 unk00[0xF4];
    /* 0xF4 */ u32 scissorX;
    /* 0xF8 */ u32 scissorY;
    /* 0xFC */ u32 scissorWidth;
    /* 0x100 */ u32 scissorHeight;
} CameraData;
typedef struct Camera {
    /* 0x00 */ CameraData *data;
} Camera;

/* Sets the part of the screen the camera may draw to, in pixels. */
void nw4r_g3d_Camera_SetScissor(Camera *self, u32 x, u32 y, u32 width, u32 height) {
    CameraData *data = self->data;

    if (data != NULL) {
        data->scissorX = x;
        data->scissorY = y;
        data->scissorWidth = width;
        data->scissorHeight = height;
    }
}

/* 80235D60 size 0x9C exact match: +0xDC */
void SetViewport__Q34nw4r3g3d6CameraFffff(void **arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    void *temp_r31;
    void *temp_r4;

    temp_r4 = *arg0;
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, f32 *, 0xDC) = farg0;
        M2C_FIELD(temp_r4, f32 *, 0xE0) = farg1;
        M2C_FIELD(temp_r4, f32 *, 0xE4) = farg2;
        M2C_FIELD(temp_r4, f32 *, 0xE8) = farg3;
        temp_r31 = *arg0;
        if (temp_r31 != NULL) {
            M2C_FIELD(temp_r31, u32 *, 0xF4) = (u32) farg0;
            M2C_FIELD(temp_r31, u32 *, 0xF8) = (u32) farg1;
            M2C_FIELD(temp_r31, u32 *, 0xFC) = (u32) farg2;
            M2C_FIELD(temp_r31, u32 *, 0x100) = (u32) farg3;
        }
    }
}

/* 80235DFC size 0x70 exact match: CameraData fields, object order */
void GetViewport__Q34nw4r3g3d6CameraCFPfPfPfPfPfPf(void **arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6) {
    void *temp_r3;

    temp_r3 = *arg0;
    if (temp_r3 != NULL) {
        if (arg1 != NULL) {
            *arg1 = M2C_FIELD(temp_r3, f32 *, 0xDC);
        }
        if (arg2 != NULL) {
            *arg2 = M2C_FIELD(temp_r3, f32 *, 0xE0);
        }
        if (arg3 != NULL) {
            *arg3 = M2C_FIELD(temp_r3, f32 *, 0xE4);
        }
        if (arg4 != NULL) {
            *arg4 = M2C_FIELD(temp_r3, f32 *, 0xE8);
        }
        if (arg5 != NULL) {
            *arg5 = M2C_FIELD(temp_r3, f32 *, 0xEC);
        }
        if (arg6 != NULL) {
            *arg6 = M2C_FIELD(temp_r3, f32 *, 0xF0);
        }
    }
}

/* 80235E6C size 0x60 exact match: CameraData fields, object order */
void GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34(void **arg0, s32 arg1) {
    void *temp_r31;

    if (arg1 != 0) {
        temp_r31 = *arg0;
        if (temp_r31 != NULL) {
            if (!(M2C_FIELD(temp_r31, s32 *, 0x70) & 8)) {
                UpdateCameraMtx__Q34nw4r3g3d6CameraCFv();
            }
            PSMTXCopy(temp_r31, arg1);
        }
    }
}
