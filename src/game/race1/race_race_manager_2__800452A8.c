/* game/race1/race_race_manager_2__800452A8.c: RaceManager_SetupViewports. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800452A8 size 0x848 tested: lays out 1, 2 or 4 player split screens | live: 2 players: off, picture is not split */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern void *g_padManager;
extern void *g_sceneManager;
s32 Pad_IsTrigAny(void *padManager, u32 buttons);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneManager_SetFadeEnabled(void *sceneManager, s32 enabled);
void SceneManager_SetFadeColor(void *sceneManager, u8 red, u8 green, u8 blue, u8 alpha);
typedef struct GraphicsView {
    u8 unk0[0x18];
    u8 wide;            /* 0x18 16:9 picture */
    u8 unk19;
    u16 width;          /* 0x1A */
    u16 height;         /* 0x1C */
} GraphicsView;
typedef struct SceneLayerView {
    u8 unk0[0x60];
    f32 orthoWidth;     /* 0x60 */
    f32 orthoHeight;    /* 0x64 */
} SceneLayerView;
extern GraphicsView *g_graphics;
void SceneLayer_SetViewport(void *layer, s32 x, s32 y, s32 width, s32 height);
void SceneLayer_SetScissor(void *layer, s32 x, s32 y, s32 width, s32 height);
void SceneLayer_SetAspect(void *layer, f32 aspect);
void SceneLayer_SetFovy(void *layer, f32 fovy);
void SceneLayer_SetFar(void *layer, f32 distance);
void RaceCamera_SetFovy(void *camera, f32 fovy);
void RaceCamera_SetBackFovy(void *camera, f32 value);
void Stage_SetViewCount(Stage *stage, s32 count);

static inline void SetOrthoSize(SceneLayerView *layer, f32 aspect) {
    f32 width;
    f32 height;

    height = 45.0f;
    width = height * aspect;
    layer->orthoWidth = width;
    layer->orthoHeight = height;
}

/* Splits the screen for one, two or four cameras. */
void RaceManager_SetupViewports(RaceManager *self) {
    f32 aspect;
    f32 pixelAspect = 1.0f;
    s32 width;
    s32 height;
    f32 orthoHeight;
    f32 orthoWidth;
    f32 cameraFovy;
    f32 cameraBack;
    s32 i;

    if (g_graphics->wide) {
        pixelAspect = 0.75f;
    }
    width = g_graphics->width;
    height = g_graphics->height;
    cameraFovy = 75.0f;
    cameraBack = 30.0f;
    if (self->cameraCount == 1) {
        void *mainLayer;
        void *farLayer;
        void *skyLayer;
        void *effectLayer;
        void *orthoLayer;
        void *frontLayer;

        aspect = width / (height * pixelAspect);
        mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
        farLayer = SceneManager_GetLayer(g_sceneManager, 6);
        skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
        effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
        orthoLayer = SceneManager_GetLayer(g_sceneManager, 24);
        frontLayer = SceneManager_GetLayer(g_sceneManager, 14);
        SceneLayer_SetViewport(mainLayer, 0, 0, width, height);
        SceneLayer_SetScissor(mainLayer, 0, 0, width, height);
        SceneLayer_SetAspect(mainLayer, aspect);
        SceneLayer_SetFovy(mainLayer, 75.0f);
        SceneLayer_SetViewport(farLayer, 0, 0, width, height);
        SceneLayer_SetScissor(farLayer, 0, 0, width, height);
        SceneLayer_SetAspect(farLayer, aspect);
        SceneLayer_SetFovy(farLayer, 75.0f);
        SceneLayer_SetViewport(skyLayer, 0, 0, width, height);
        SceneLayer_SetScissor(skyLayer, 0, 0, width, height);
        SceneLayer_SetAspect(skyLayer, aspect);
        SceneLayer_SetFovy(skyLayer, 75.0f);
        SceneLayer_SetFar(skyLayer, 1000.0f);
        SceneLayer_SetViewport(effectLayer, 0, 0, width, height);
        SceneLayer_SetScissor(effectLayer, 0, 0, width, height);
        SceneLayer_SetAspect(effectLayer, aspect);
        SceneLayer_SetFovy(effectLayer, 75.0f);
        SceneLayer_SetViewport(frontLayer, 0, 0, width, height);
        SceneLayer_SetScissor(frontLayer, 0, 0, width, height);
        SceneLayer_SetAspect(frontLayer, aspect);
        SceneLayer_SetFovy(frontLayer, 75.0f);
        SceneLayer_SetViewport(orthoLayer, 0, 0, width, height);
        SceneLayer_SetScissor(orthoLayer, 0, 0, width, height);
        SetOrthoSize((SceneLayerView *)orthoLayer, aspect);
    } else if (self->cameraCount == 2) {
        width /= 2;
        aspect = width / (height * pixelAspect);
        {
            s32 i;

            for (i = 0; i < 2; i++) {
                void *mainLayer;
                void *farLayer;
                void *skyLayer;
                void *effectLayer;
                void *orthoLayer;
                void *frontLayer;

                mainLayer = SceneManager_GetLayer(g_sceneManager, i + 10);
                farLayer = SceneManager_GetLayer(g_sceneManager, i + 6);
                skyLayer = SceneManager_GetLayer(g_sceneManager, i + 2);
                effectLayer = SceneManager_GetLayer(g_sceneManager, i + 20);
                orthoLayer = SceneManager_GetLayer(g_sceneManager, i + 24);
                frontLayer = SceneManager_GetLayer(g_sceneManager, i + 14);
                SceneLayer_SetViewport(mainLayer, i * width, 0, width, height);
                SceneLayer_SetScissor(mainLayer, i * width, 0, width, height);
                SceneLayer_SetAspect(mainLayer, aspect);
                SceneLayer_SetFovy(mainLayer, 100.0f);
                SceneLayer_SetViewport(farLayer, i * width, 0, width, height);
                SceneLayer_SetScissor(farLayer, i * width, 0, width, height);
                SceneLayer_SetAspect(farLayer, aspect);
                SceneLayer_SetFovy(farLayer, 100.0f);
                SceneLayer_SetViewport(skyLayer, i * width, 0, width, height);
                SceneLayer_SetScissor(skyLayer, i * width, 0, width, height);
                SceneLayer_SetAspect(skyLayer, aspect);
                SceneLayer_SetFovy(skyLayer, 100.0f);
                SceneLayer_SetFar(skyLayer, 1000.0f);
                SceneLayer_SetViewport(effectLayer, i * width, 0, width, height);
                SceneLayer_SetScissor(effectLayer, i * width, 0, width, height);
                SceneLayer_SetAspect(effectLayer, aspect);
                SceneLayer_SetFovy(effectLayer, 100.0f);
                SceneLayer_SetViewport(frontLayer, i * width, 0, width, height);
                SceneLayer_SetScissor(frontLayer, i * width, 0, width, height);
                SceneLayer_SetAspect(frontLayer, aspect);
                SceneLayer_SetFovy(frontLayer, 100.0f);
                SceneLayer_SetViewport(orthoLayer, i * width, 0, width, height);
                SceneLayer_SetScissor(orthoLayer, i * width, 0, width, height);
                SetOrthoSize((SceneLayerView *)orthoLayer, aspect);
            }
        }
        cameraFovy = 100.0f;
        cameraBack = 60.0f;
    } else {
        width /= 2;
        height /= 2;
        aspect = width / (height * pixelAspect);
        {
            s32 i;

            for (i = 0; i < 4; i++) {
                void *mainLayer;
                void *farLayer;
                void *skyLayer;
                void *effectLayer;
                void *orthoLayer;
                void *frontLayer;
                s32 x;
                s32 y;

                mainLayer = SceneManager_GetLayer(g_sceneManager, i + 10);
                farLayer = SceneManager_GetLayer(g_sceneManager, i + 6);
                skyLayer = SceneManager_GetLayer(g_sceneManager, i + 2);
                effectLayer = SceneManager_GetLayer(g_sceneManager, i + 20);
                orthoLayer = SceneManager_GetLayer(g_sceneManager, i + 24);
                frontLayer = SceneManager_GetLayer(g_sceneManager, i + 14);
                x = i % 2 * width;
                y = i / 2 * height;
                SceneLayer_SetViewport(mainLayer, x, y, width, height);
                SceneLayer_SetScissor(mainLayer, x, y, width, height);
                SceneLayer_SetAspect(mainLayer, aspect);
                SceneLayer_SetFovy(mainLayer, 75.0f);
                SceneLayer_SetViewport(farLayer, x, y, width, height);
                SceneLayer_SetScissor(farLayer, x, y, width, height);
                SceneLayer_SetAspect(farLayer, aspect);
                SceneLayer_SetFovy(farLayer, 75.0f);
                SceneLayer_SetViewport(skyLayer, x, y, width, height);
                SceneLayer_SetScissor(skyLayer, x, y, width, height);
                SceneLayer_SetAspect(skyLayer, aspect);
                SceneLayer_SetFovy(skyLayer, 75.0f);
                SceneLayer_SetFar(skyLayer, 1000.0f);
                SceneLayer_SetViewport(effectLayer, x, y, width, height);
                SceneLayer_SetScissor(effectLayer, x, y, width, height);
                SceneLayer_SetAspect(effectLayer, aspect);
                SceneLayer_SetFovy(effectLayer, 75.0f);
                SceneLayer_SetViewport(frontLayer, x, y, width, height);
                SceneLayer_SetScissor(frontLayer, x, y, width, height);
                SceneLayer_SetAspect(frontLayer, aspect);
                SceneLayer_SetFovy(frontLayer, 75.0f);
                SceneLayer_SetViewport(orthoLayer, x, y, width, height);
                SceneLayer_SetScissor(orthoLayer, x, y, width, height);
                orthoHeight = 45.0f;
                orthoWidth = orthoHeight * aspect;
                ((SceneLayerView *)orthoLayer)->orthoWidth = orthoWidth;
                ((SceneLayerView *)orthoLayer)->orthoHeight = orthoHeight;
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < self->cameraCount; i++) {
            RaceCamera_SetFovy(self->cameras[i], cameraFovy);
            RaceCamera_SetBackFovy(self->cameras[i], cameraBack);
        }
    }
    Stage_SetViewCount(self->stage, self->cameraCount);
}
