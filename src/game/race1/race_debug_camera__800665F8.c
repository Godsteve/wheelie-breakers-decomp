/* game/race1/race_debug_camera__800665F8.c: DebugMenu_UpdateMenu. Belongs to game/race1/race_debug_camera.c, kept apart because its declarations differ from its neighbours'. */
/* 800665F8 size 0x3F0 proven: cursor and value changes of the same list */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

#pragma cplusplus on
extern "C" {
typedef struct PadManager PadManager;
typedef struct SceneManager SceneManager;
typedef struct SceneLayer SceneLayer;
typedef struct DebugMenuRace {
    u8 unk0[0x30];
    void *camera; /* 0x30 RaceCamera */
} DebugMenuRace;
typedef struct DebugMenu {
    s32 page; /* 0x0 0 menu, 1 free camera */
    s32 cursor; /* 0x4 */
    s32 lineCount; /* 0x8 */
    u8 unkC[0x4];
    DebugMenuRace *race; /* 0x10 RaceManager */
    bool areaInfo; /* 0x14 */
    u8 unk15[0x3];
    s32 outputMem; /* 0x18 0 or 1 */
} DebugMenu;

extern PadManager *g_padManager;
extern SceneManager *g_sceneManager;

s32 Pad_IsRepeatRaw(PadManager *self, s32 player, u32 button);
s32 Pad_IsTrigRaw(PadManager *self, s32 player, u32 button);
SceneLayer *SceneManager_GetLayer(SceneManager *manager, s32 index);
f32 SceneLayer_GetFovy(SceneLayer *self);
void SceneLayer_SetFovy(SceneLayer *self, f32 fovy);
f32 RaceCamera_GetBehindHeight(void *self);
void RaceCamera_SetBehindHeight(void *self, f32 value);
f32 RaceCamera_GetBehindDistance(void *self);
void RaceCamera_SetBehindDistance(void *self, f32 value);
f32 RaceCamera_GetBehindPitch(void *self);
void RaceCamera_SetBehindPitch(void *self, f32 value);
void RaceCamera_Update(void *self);
void RaceCamera_ApplyToLayers(void *self, SceneLayer *a, SceneLayer *b, SceneLayer *c, SceneLayer *d, SceneLayer *e);

}

/* up and down choose a line, left and right change its value; result: 1 continue, 2 exit, 3 replay */
extern "C" s32 DebugMenu_UpdateMenu(DebugMenu *self) {
    PadManager *pad = g_padManager;
    s32 result = 0;
    SceneLayer *mainLayer;
    SceneLayer *stageLayer;
    SceneLayer *skyLayer;
    SceneLayer *effectLayer;
    SceneLayer *frontLayer;
    void *camera;
    s32 step;
    f32 value;

    if (Pad_IsRepeatRaw(pad, 0, 8)) {
        self->cursor--;
    }
    if (Pad_IsRepeatRaw(pad, 0, 4)) {
        self->cursor++;
    }
    if (self->cursor > self->lineCount - 1) {
        self->cursor = 0;
    } else if (self->cursor < 0) {
        self->cursor = self->lineCount - 1;
    }
    mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
    stageLayer = SceneManager_GetLayer(g_sceneManager, 6);
    skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
    effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
    frontLayer = SceneManager_GetLayer(g_sceneManager, 14);
    step = 0;
    if (Pad_IsRepeatRaw(pad, 0, 1)) {
        step = -1;
    }
    if (Pad_IsRepeatRaw(pad, 0, 2)) {
        step++;
    }
    if (step != 0) {
        switch (self->cursor) {
        case 3: {
            f32 fovy = SceneLayer_GetFovy(mainLayer);

            fovy += step;

            SceneLayer_SetFovy(mainLayer, fovy);
            SceneLayer_SetFovy(stageLayer, fovy);
            SceneLayer_SetFovy(skyLayer, fovy);
            SceneLayer_SetFovy(effectLayer, fovy);
            SceneLayer_SetFovy(frontLayer, fovy);
            break;
        }
        case 4:
            camera = self->race->camera;
            value = RaceCamera_GetBehindHeight(camera);
            value += 0.1f * step;
            RaceCamera_SetBehindHeight(camera, value);
            RaceCamera_Update(camera);
            RaceCamera_ApplyToLayers(camera, mainLayer, stageLayer, skyLayer, effectLayer, frontLayer);
            break;
        case 5:
            camera = self->race->camera;
            value = RaceCamera_GetBehindDistance(camera);
            value += 0.1f * step;
            RaceCamera_SetBehindDistance(camera, value);
            RaceCamera_Update(camera);
            RaceCamera_ApplyToLayers(camera, mainLayer, stageLayer, skyLayer, effectLayer, frontLayer);
            break;
        case 6: {
            f32 degrees;

            camera = self->race->camera;
            degrees = 180.0f * RaceCamera_GetBehindPitch(camera) / 3.1415927f;
            RaceCamera_SetBehindPitch(camera, 3.1415927f * (degrees + 0.1f * step) / 180.0f);
            RaceCamera_Update(camera);
            RaceCamera_ApplyToLayers(camera, mainLayer, stageLayer, skyLayer, effectLayer, frontLayer);
            break;
        }
        case 7:
            self->areaInfo = !self->areaInfo;
            break;
        case 8:
            self->outputMem += step;
            if (self->outputMem > 1) {
                self->outputMem = 0;
            }
            if (self->outputMem < 0) {
                self->outputMem = 1;
            }
            break;
        }
    }
    if (Pad_IsTrigRaw(pad, 0, 0x800)) {
        switch (self->cursor) {
        case 0:
            result = 1;
            break;
        case 1:
            self->page = 1;
            break;
        case 2:
            result = 3;
            break;
        case 7:
        case 8:
            break;
        case 9:
            result = 2;
            break;
        }
    } else if (Pad_IsTrigRaw(pad, 0, 0x10)) {
        result = 1;
    }
    return result;
}
#pragma cplusplus reset
