/* game/engine/system_home_button__80023628.c: HomeButton_Draw. Belongs to game/engine/system_home_button.c, kept apart because its declarations differ from its neighbours'. */
/* 80023628 size 0x104 proven: HBMDraw */
#include "wb/engine.h"

typedef struct GraphicsSize { u8 unk0[0x18]; u8 widescreen; u8 unk19[5]; u16 width; u16 height; } GraphicsSize;
extern GraphicsSize *g_graphics;
void GXDrawDone(void);
void C_MTXOrtho(f32 mtx[4][4], f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ);
void GXSetProjection(f32 mtx[4][4], s32 type);
void HBMDraw(void);

/* Draws the Home menu while it is open (state 2). */
void HomeButton_Draw(s32 *state) {
    f32 projection[4][4];
    f32 scaleX;
    f32 scaleY;
    f32 width;
    f32 height;

    switch (*state) {
    case 2:
        GXDrawDone();
        width = g_graphics->width;
        height = g_graphics->height;
        /* The projection is sized for a menu picture of 832 x 456 in widescreen and 608 x 456 otherwise. */
        if (g_graphics->widescreen) {
            scaleX = width / 686.0f;
            scaleY = height / 456.0f;
            C_MTXOrtho(projection, 228.0f * scaleY, 228.0f * -scaleY, 416.0f * -scaleX, 416.0f * scaleX, 0.0f, 500.0f);
        } else {
            scaleX = width / 670.0f;
            scaleY = height / 456.0f;
            C_MTXOrtho(projection, 228.0f * scaleY, 228.0f * -scaleY, 304.0f * -scaleX, 304.0f * scaleX, 0.0f, 500.0f);
        }
        GXSetProjection(projection, 1);
        HBMDraw();
        break;
    }
}
