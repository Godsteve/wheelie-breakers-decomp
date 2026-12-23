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
