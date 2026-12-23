/* game/engine/system_scene_manager__8001D2E4.c: SceneManager_Draw. Belongs to game/engine/system_scene_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8001D2E4 size 0x5F0 proven: draws all layers, filters, effects and fades */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct FilterColor { u8 r, g, b, a; };
typedef f32 Mtx44[4][4];
struct GraphicsView {
    u8 unk0[0x1A];
    u16 width; /* 0x1A */
    u16 height; /* 0x1C */
    u8 unk1E[0x8];
    u8 clearChanged; /* 0x26 */
};
struct SceneManagerView {
    SceneLayer *layers; /* 0x00 */
    void *scnRoots[9]; /* 0x04 */
    ScreenFilter *filter; /* 0x28 */
    u8 outlineEnabled; /* 0x2C */
    u8 outlineSkip; /* 0x2D */
    u8 unk2E[0x6];
    void (*preDrawCallback)(s32 layer, void *arg); /* 0x34 */
    void *preDrawArg; /* 0x38 */
    u8 captureRequested; /* 0x3C */
    u8 captureDraw; /* 0x3D */
    u8 captureAlpha; /* 0x3E */
};
extern GraphicsView *g_graphics;
extern EffectManager *g_effectManager;
void CLwGraphics_GetClearColor(GraphicsView *self, u8 *r, u8 *g, u8 *b);
void CLwGraphics_ClearZ(GraphicsView *self);
void ScreenFilter_FillRect(ScreenFilter *self, FilterColor color, f32 left, f32 right, f32 top, f32 bottom);
void ScreenFilter_DrawOutline(ScreenFilter *self);
void ScreenFilter_Capture(ScreenFilter *self);
void ScreenFilter_DrawCapture(ScreenFilter *self, u8 alpha);
void G3dReset__Q24nw4r3g3dFv(void);
void Invalidate__Q34nw4r3g3d8G3DStateFUl(u32 flags);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetAlphaUpdate(u8 enable);
void GXSetZMode(u8 enable, s32 func, u8 update);
void GXSetViewport(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ);
void GXSetScissor(u32 x, u32 y, u32 width, u32 height);
void SceneLayer_Draw(SceneLayer *self, s32 clearedZ);
void SceneLayer_GetViewMtx(SceneLayer *self, MTX34 *out);
void SceneLayer_GetProjMtx(SceneLayer *self, Mtx44 out);
void SceneLayer_ApplyViewport(SceneLayer *self);
s32 SceneLayer_IsFadeEnabled(SceneLayer *self);
void SceneLayer_GetFadeColor(SceneLayer *self, FilterColor *color);
void SceneLayer_GetViewport(SceneLayer *self, s32 *x, s32 *y, s32 *width, s32 *height);
void EffectManager_Draw(EffectManager *self, Mtx44 projection, MTX34 *view);
void EffectManager_Draw2D(EffectManager *self, Mtx44 projection, MTX34 *view);
void EffectManager_ClearDraw(EffectManager *self);
void Mtx34_ctor(MTX34 *self);
void Mtx34_dtor(MTX34 *self, s16 inCharge);
/* Draws all layers: 0-17 the world (1 is a flat menu background), 20-23 behind the effects of layers 10-13, 24-27 the lens flare, 18 the
   menus and the race display with the 2D effects, 19 the picture for a disc error on a black screen. */
void SceneManager_Draw(SceneManagerView *self) {
    u8 hasObjects[18];

    if (g_graphics->clearChanged) {
        FilterColor color;

        CLwGraphics_GetClearColor(g_graphics, &color.r, &color.g, &color.b);
        color.a = 255;
        f32 screenWidth = g_graphics->width;
        f32 screenHeight = g_graphics->height;
        ScreenFilter_FillRect(self->filter, color, 0.0f, screenWidth, 0.0f, screenHeight);
    }
    G3dReset__Q24nw4r3g3dFv();
    GXSetBlendMode(0, 4, 5, 3);
    GXSetAlphaUpdate(1);
    for (s32 i = 0; i < 18; i++) {
        s32 clearedZ = 0;

        if (i == 6) {
            GXSetViewport(0.0f, 0.0f, g_graphics->width, g_graphics->height, 0.0f, 1.0f);
            GXSetScissor(0, 0, g_graphics->width, g_graphics->height);
            CLwGraphics_ClearZ(g_graphics);
            Invalidate__Q34nw4r3g3d8G3DStateFUl(0x7FF);
            G3dReset__Q24nw4r3g3dFv();
            clearedZ = 1;
        }
        if (self->preDrawCallback != NULL) {
            self->preDrawCallback(i, self->preDrawArg);
        }
        hasObjects[i] = self->layers[i].objectCount > 0;
        SceneLayer_Draw(&self->layers[i], clearedZ);
    }
    f32 width = g_graphics->width;
    f32 height = g_graphics->height;
    GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 1.0f);
    u32 scissorWidth = g_graphics->width;
    u32 scissorHeight = g_graphics->height;
    GXSetScissor(0, 0, scissorWidth, scissorHeight);
    if (self->outlineEnabled && !self->outlineSkip) {
        ScreenFilter_DrawOutline(self->filter);
    }
    self->outlineSkip = 0;
    G3dReset__Q24nw4r3g3dFv();
    Invalidate__Q34nw4r3g3d8G3DStateFUl(0x7FF);
    GXSetAlphaUpdate(0);
    for (s32 i = 20; i <= 23; i++) {
        SceneLayer_Draw(&self->layers[i], 0);
    }
    for (s32 i = 10; i <= 13; i++) {
        s32 draw = 0;

        if (i == 10) {
            draw = 1;
        } else if (hasObjects[i]) {
            draw = 1;
        }
        if (draw) {
            MTX34 view;
            Mtx44 projection;

            Mtx34_ctor(&view);
            SceneLayer_GetViewMtx(&self->layers[i], &view);
            SceneLayer_GetProjMtx(&self->layers[i], projection);
            SceneLayer_ApplyViewport(&self->layers[i]);
            EffectManager_Draw(g_effectManager, projection, &view);
            Mtx34_dtor(&view, -1);
        }
    }
    GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 1.0f);
    GXSetScissor(0, 0, scissorWidth, scissorHeight);
    G3dReset__Q24nw4r3g3dFv();
    Invalidate__Q34nw4r3g3d8G3DStateFUl(0x7FF);
    CLwGraphics_ClearZ(g_graphics);
    GXSetZMode(1, 3, 1);
    for (s32 i = 24; i <= 27; i++) {
        SceneLayer_Draw(&self->layers[i], 0);
    }
    if (self->captureRequested) {
        self->captureRequested = 0;
        ScreenFilter_Capture(self->filter);
    }
    GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 1.0f);
    GXSetScissor(0, 0, scissorWidth, scissorHeight);
    for (s32 i = 10; i <= 13; i++) {
        if (SceneLayer_IsFadeEnabled(&self->layers[i])) {
            FilterColor color;
            s32 x, y, w, h;

            SceneLayer_GetFadeColor(&self->layers[i], &color);
            SceneLayer_GetViewport(&self->layers[i], &x, &y, &w, &h);
            f32 left = x, right = x + w, top = y, bottom = y + h;
            ScreenFilter_FillRect(self->filter, color, left, right, top, bottom);
        }
    }
    if (self->captureDraw) {
        ScreenFilter_DrawCapture(self->filter, self->captureAlpha);
    }
    G3dReset__Q24nw4r3g3dFv();
    Invalidate__Q34nw4r3g3d8G3DStateFUl(0x7FF);
    CLwGraphics_ClearZ(g_graphics);
    GXSetZMode(1, 3, 1);
    SceneLayer_Draw(&self->layers[18], 0);
    MTX34 view;
    Mtx44 projection;
    Mtx34_ctor(&view);
    SceneLayer_GetViewMtx(&self->layers[18], &view);
    SceneLayer_GetProjMtx(&self->layers[18], projection);
    EffectManager_Draw2D(g_effectManager, projection, &view);
    Mtx34_dtor(&view, -1);
    if (self->layers[19].objectCount > 0) {
        FilterColor black;

        black.r = 0;
        black.g = 0;
        black.b = 0;
        black.a = 255;
        f32 screenWidth = g_graphics->width;
        f32 screenHeight = g_graphics->height;
        ScreenFilter_FillRect(self->filter, black, 0.0f, screenWidth, 0.0f, screenHeight);
        G3dReset__Q24nw4r3g3dFv();
        Invalidate__Q34nw4r3g3d8G3DStateFUl(0x7FF);
        CLwGraphics_ClearZ(g_graphics);
        GXSetZMode(1, 3, 1);
        SceneLayer_Draw(&self->layers[19], 0);
    }
    EffectManager_ClearDraw(g_effectManager);
}
}
#pragma cplusplus reset
