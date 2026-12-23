/* game/race1/race_debug_camera__800658C0.c: DebugCameraMove_Update. Belongs to game/race1/race_debug_camera.c, kept apart because its declarations differ from its neighbours'. */
/* 800658C0 size 0x5E4 likely: pad input to camera move | live: not reached */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC_LIBRARY
#define WB_VEC3_REVERSED
#include "wb/vec_r3d.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
struct SceneLayer;
struct DebugCameraMove {
    f32 speed; /* 0x00 */
};
extern void *g_padManager;
extern void *g_sceneManager;
SceneLayer *SceneManager_GetLayer(void *self, s32 index);
VEC3 SceneLayer_GetCameraPos(SceneLayer *layer);
VEC3 SceneLayer_GetCameraTarget(SceneLayer *layer);
void SceneLayer_SetCameraPos(SceneLayer *layer, VEC3 pos);
void SceneLayer_SetCameraTarget(SceneLayer *layer, VEC3 target);
f32 Pad_GetStickX(void *pads, s32 pad);
f32 Pad_GetStickY(void *pads, s32 pad);
s32 Pad_IsHoldRaw(void *pads, s32 pad, u32 button);
VEC3 Vec3_Normalize(VEC3 v);
void Mtx34_ctor(RaceMtx *mtx);
void Mtx34_dtor(RaceMtx *mtx, s32 mode);
void Mtx34_SetRotXYZRad(RaceMtx *mtx, f32 x, f32 y, f32 z);
VEC3 Mtx34_MultVec(const RaceMtx *mtx, const VEC3 *pos);
void DebugCameraMove_Orbit(DebugCameraMove *self, VEC3 *pos, VEC3 *target, f32 pitch, f32 yaw, f32 distance);

/* moves the race camera with the pad: the stick turns it around its target, the cross moves both; 0x400 = up and down */
void DebugCameraMove_Update(DebugCameraMove *self) {
    void *pads = g_padManager;
    SceneLayer *layer10 = SceneManager_GetLayer(g_sceneManager, 10);
    SceneLayer *layer6 = SceneManager_GetLayer(g_sceneManager, 6);
    SceneLayer *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
    SceneLayer *layer20 = SceneManager_GetLayer(g_sceneManager, 20);
    SceneLayer *layer14 = SceneManager_GetLayer(g_sceneManager, 14);
    RaceMtx quarterTurn;
    VEC3 pos;
    VEC3 target;

    pos = SceneLayer_GetCameraPos(layer10);
    target = SceneLayer_GetCameraTarget(layer10);
    f32 stickX = Pad_GetStickX(pads, 0) / 50.0f;
    f32 stickY = Pad_GetStickY(pads, 0) / 50.0f;
    f32 distance = 0.0f;
    if (Pad_IsHoldRaw(pads, 0, 0x4000)) {
        distance = 0.1f;
    } else if (Pad_IsHoldRaw(pads, 0, 0x2000)) {
        distance = -0.1f;
    }
    DebugCameraMove_Orbit(self, &pos, &target, stickY, stickX, distance);

    VEC3 dir = target - pos;
    dir.y = 0.0f;
    dir = Vec3_Normalize(dir);
    Mtx34_ctor(&quarterTurn);
    Mtx34_SetRotXYZRad(&quarterTurn, 0.0f, 1.5707964f, 0.0f);
    VEC3 side = Mtx34_MultVec(&quarterTurn, &dir);
    VEC3 move(0.0f, 0.0f, 0.0f);
    if (Pad_IsHoldRaw(pads, 0, 8)) {
        if (Pad_IsHoldRaw(pads, 0, 0x400)) {
            move.y = 0.5f;
        } else {
            move = dir * 0.5f;
        }
    } else if (Pad_IsHoldRaw(pads, 0, 4)) {
        if (Pad_IsHoldRaw(pads, 0, 0x400)) {
            move.y = -0.5f;
        } else {
            move = dir * -0.5f;
        }
    } else if (Pad_IsHoldRaw(pads, 0, 2)) {
        if (!Pad_IsHoldRaw(pads, 0, 0x400)) {
            move = side * -0.5f;
        }
    } else if (Pad_IsHoldRaw(pads, 0, 1)) {
        if (!Pad_IsHoldRaw(pads, 0, 0x400)) {
            move = side * 0.5f;
        }
    }
    move *= self->speed;
    pos += move;
    target += move;
    SceneLayer_SetCameraPos(layer10, pos);
    SceneLayer_SetCameraTarget(layer10, target);
    SceneLayer_SetCameraPos(layer6, pos);
    SceneLayer_SetCameraTarget(layer6, target);
    SceneLayer_SetCameraPos(layer20, pos);
    SceneLayer_SetCameraTarget(layer20, target);
    SceneLayer_SetCameraPos(layer14, pos);
    SceneLayer_SetCameraTarget(layer14, target);

    VEC3 skyPos(0.0f, 0.0f, 0.0f);
    SceneLayer_SetCameraPos(skyLayer, skyPos);
    skyPos = target - pos;
    SceneLayer_SetCameraTarget(skyLayer, skyPos);
    Mtx34_dtor(&quarterTurn, -1);
}
}
#pragma cplusplus reset
