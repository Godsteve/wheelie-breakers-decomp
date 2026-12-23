/* game/race1/race_race_manager_2__80046150.c: RaceManager_DrawStartCamera. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80046150 size 0x25C tested: draw handler for the start camera | live: off: start camera picture vanishes (state 3) */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 { f32 m[3][4]; };
struct SceneManager;
struct SceneLayer;
extern SceneManager *g_sceneManager;
SceneLayer *SceneManager_GetLayer(SceneManager *self, s32 layer);
void Stage_Draw(Stage *self, SceneLayer *farLayer, SceneLayer *skyLayer, SceneLayer *effectLayer);
void Racer_Draw(void *racer, SceneLayer *layer, SceneLayer *effectLayer, SceneLayer *layer3);
VEC3 Mtx34_MultVec(const Mtx34 *mtx, const VEC3 *in);
void SceneLayer_SetCameraPos(SceneLayer *self, VEC3 pos);
void SceneLayer_SetCameraTarget(SceneLayer *self, VEC3 target);
void RaceRankingHud_Draw(void *hud);

/* race start: the stage and all racers seen by the start camera */
void RaceManager_DrawStartCamera(RaceManager *self) {
    SceneLayer *racerLayer = SceneManager_GetLayer(g_sceneManager, 10);
    SceneLayer *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
    SceneLayer *stageLayer = SceneManager_GetLayer(g_sceneManager, 6);
    SceneLayer *effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
    SceneLayer *layer14 = SceneManager_GetLayer(g_sceneManager, 14);

    Stage_Draw(self->stage, stageLayer, skyLayer, effectLayer);
    for (s32 i = 0; i < self->racerCount; i++) {
        Racer_Draw(self->racers[i], racerLayer, effectLayer, layer14);
    }

    VEC3 target = Mtx34_MultVec((Mtx34 *)self->introMtx, (VEC3 *)&self->cameraTarget);
    VEC3 pos = Mtx34_MultVec((Mtx34 *)self->introMtx, (VEC3 *)&self->cameraPos);
    SceneLayer_SetCameraPos(racerLayer, pos);
    SceneLayer_SetCameraTarget(racerLayer, target);
    SceneLayer_SetCameraPos(stageLayer, pos);
    SceneLayer_SetCameraTarget(stageLayer, target);
    SceneLayer_SetCameraPos(effectLayer, pos);
    SceneLayer_SetCameraTarget(effectLayer, target);

    /* the sky only turns */
    VEC3 skyVec(0.0f, 0.0f, 0.0f);
    SceneLayer_SetCameraPos(skyLayer, skyVec);
    skyVec = target - pos;
    SceneLayer_SetCameraTarget(skyLayer, skyVec);
    RaceRankingHud_Draw(self->hud->part78);
}
}
#pragma cplusplus reset
