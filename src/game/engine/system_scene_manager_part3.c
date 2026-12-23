/* game/engine/system_scene_manager_part3.c  0x8001D8D4-0x8001DA70. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void GXSetScissor(u32 x, u32 y, u32 width, u32 height);
void GXSetViewport(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ);
void *GetFog__Q34nw4r3g3d7ScnRootFi(void *scnRoot, s32 fogId);
void SceneManager_DrawFade(SceneManager *self);
void *SceneManager_GetLayerFog(SceneManager *self, s32 layer, s32 fogId);
void SceneManager_RequestCapture(SceneManager *self);
void SceneManager_SetCaptureDraw(SceneManager *self, s8 arg1, s8 arg2);
void SceneManager_SetPreDrawCallback(SceneManager *self, s32 arg1, s32 arg2);
void ScreenFilter_FillRect(ScreenFilter *filter, ColorRGBA color, f32 left, f32 right, f32 top, f32 bottom);
extern CLwGraphics *g_graphics;

/* 8001D8D4 size 0x10C proven: full screen quad in fade colour */
/* Covers the whole screen with the fade colour when a fade is active. The alpha value of the colour sets how
 * strong it is. */
void SceneManager_DrawFade(SceneManager *self) {
    if (self->fadeEnabled) {
        u16 width = g_graphics->width;
        u16 height = g_graphics->height;
        f32 right = width;
        f32 bottom = height;
        ColorRGBA color;

        /* Draw over the full screen, whatever the last layer used. */
        GXSetViewport(0.0f, 0.0f, right, bottom, 0.0f, 1.0f);
        GXSetScissor(0, 0, width, height);
        color.r = self->fadeR;
        color.g = self->fadeG;
        color.b = self->fadeB;
        color.a = self->fadeA;
        ScreenFilter_FillRect(self->filter, color, 0.0f, right, 0.0f, bottom);
    }
}

/* 8001D9E0 size 0x6C tested: picks the ScnRoot by layer index, returns its fog data (index < 32, 0x30 stride at 2278) | live: returned a fog inside the scene root used by each of layers 6, 10, 14 and 20 */
/* Returns a fog object for a layer. The layer number is first turned into a scene root: 6-9, 14-17 and
 * 20-23 have their own, every other number gives the fog of root 0. */
void *SceneManager_GetLayerFog(SceneManager *self, s32 layer, s32 fogId) {
    switch (layer) {
    case 6:
    case 7:
    case 8:
    case 9:
        return GetFog__Q34nw4r3g3d7ScnRootFi(self->scnRoots[1], fogId);
    case 20:
    case 21:
    case 22:
    case 23:
        return GetFog__Q34nw4r3g3d7ScnRootFi(self->scnRoots[5], fogId);
    case 14:
    case 15:
    case 16:
    case 17:
        return GetFog__Q34nw4r3g3d7ScnRootFi(self->scnRoots[8], fogId);
    default:
        return GetFog__Q34nw4r3g3d7ScnRootFi(self->scnRoots[0], fogId);
    }
}

/* 8001DA4C size 0xC proven: stores callback 34 and argument 38 */
void SceneManager_SetPreDrawCallback(SceneManager *self, s32 arg1, s32 arg2) {
    self->preDrawCallback = (void *) arg1;
    self->preDrawArg = (void *) arg2;
}

/* 8001DA58 size 0xC proven: sets 3C, then ScreenFilter_Capture runs once */
void SceneManager_RequestCapture(SceneManager *self) {
    self->captureRequested = 1;
}

/* 8001DA64 size 0xC proven: 3D on/off, 3E alpha for ScreenFilter_DrawCapture */
void SceneManager_SetCaptureDraw(SceneManager *self, s8 arg1, s8 arg2) {
    self->captureDraw = (u8) arg1;
    self->captureAlpha = (u8) arg2;
}
