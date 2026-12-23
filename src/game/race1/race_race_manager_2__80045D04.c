/* game/race1/race_race_manager_2__80045D04.c: RaceManager_DrawVsIntro. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80045D04 size 0x3E8 tested: draw handler for the VS intro | live: off: VS intro picture vanishes (state 2) */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3b.h"
extern "C" {
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
VEC3 Mtx34_GetAxisX(const MTX34 *mtx);
VEC3 Mtx34_GetAxisY(const MTX34 *mtx);
VEC3 Mtx34_GetAxisZ(const MTX34 *mtx);
void Mtx34_SetTransColumn(MTX34 *mtx, const VEC3 *trans);
void Mtx34_dtor(MTX34 *mtx, s16 inCharge);
void Mtx34_FromQuat(MTX34 *out, const QUAT *quat);
void Quat_ctor(QUAT *self);
void Quat_Mult(QUAT *out, const QUAT *a, const QUAT *b);
void Quat_Scale(QUAT *self, f32 scale);
void Quat_Set(QUAT *self, f32 x, f32 y, f32 z, f32 w);
void dtor_8001EDEC(QUAT *self, s16 inCharge); /* Quat_dtor */

struct SceneManager;
struct SceneLayer;
struct StageView;
struct RacerView;
struct Model;
extern SceneManager *g_sceneManager;
SceneLayer *SceneManager_GetLayer(SceneManager *self, s32 layer);
void SceneLayer_SetCameraPos(SceneLayer *self, VEC3 pos);
void SceneLayer_SetCameraTarget(SceneLayer *self, VEC3 target);
void Stage_Draw(StageView *self, SceneLayer *farLayer, SceneLayer *skyLayer, SceneLayer *effectLayer);
void Racer_Draw(RacerView *self, SceneLayer *layer, SceneLayer *effectLayer, SceneLayer *layer14);
void Mtx34_ctor(MTX34 *self);
VEC3 Mtx34_MultVec(const MTX34 *self, const VEC3 *vec);
void Model_DrawMtx(Model *self, SceneLayer *layer, const MTX34 *mtx, const VEC3 *scale);
void RaceRankingHud_Draw(void *self);

/* the matrix class of the game */
struct CMtx34 : MTX34 {
    CMtx34() { Mtx34_ctor(this); }
    ~CMtx34() { Mtx34_dtor(this, -1); }
};
CMtx34 Racer_GetMatrix3CC(const RacerView *self);

struct IntroHud {
    u8 unk0[0x78];
    void *rankingHud; /* 0x78 */
};
struct IntroSetup {
    s32 mode;
    s32 unk4; /* 0x04 */
};
/* the part of RaceManager used by the "versus" scene before a race */
struct IntroRaceManager {
    IntroSetup *setup;    /* 0x00 */
    u8 unk4[0x4];
    RacerView *racers[8]; /* 0x08 */
    StageView *stage;     /* 0x28 */
    u8 unk2C[0x24];
    IntroHud *hud; /* 0x50 */
    u8 unk54[0xC];
    Model *introModel; /* 0x60 */
    u8 unk64[0xC];
    VEC3 cameraPos;    /* 0x70 */
    VEC3 cameraTarget; /* 0x7C */
    u8 unk88[0x4C];
    s32 introStep; /* 0xD4 */
    u8 unkD8[0x4];
    s32 racerCount; /* 0xDC */
    u8 unkE0[0x4];
    s32 timer; /* 0xE4 */
};

/* draws the scene in which the first two racers are shown; the camera moves with the racer */
void RaceManager_DrawVsIntro(IntroRaceManager *self) {
    SceneLayer *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
    SceneLayer *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
    SceneLayer *farLayer = SceneManager_GetLayer(g_sceneManager, 6);
    SceneLayer *effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
    SceneLayer *layer14 = SceneManager_GetLayer(g_sceneManager, 14);
    Stage_Draw(self->stage, farLayer, skyLayer, effectLayer);
    for (s32 i = 0; i < self->racerCount; i++) {
        Racer_Draw(self->racers[i], mainLayer, effectLayer, layer14);
    }
    CMtx34 mtx;
    if (self->introStep == 1) {
        mtx = Racer_GetMatrix3CC(self->racers[1]);
    } else {
        mtx = Racer_GetMatrix3CC(self->racers[0]);
    }
    if (self->setup->unk4 == 1 && self->timer > 120) {
        Model_DrawMtx(self->introModel, mainLayer, &mtx, NULL);
    }
    VEC3 target = Mtx34_MultVec(&mtx, &self->cameraTarget);
    VEC3 pos = Mtx34_MultVec(&mtx, &self->cameraPos);
    SceneLayer_SetCameraPos(mainLayer, pos);
    SceneLayer_SetCameraTarget(mainLayer, target);
    SceneLayer_SetCameraPos(farLayer, pos);
    SceneLayer_SetCameraTarget(farLayer, target);
    SceneLayer_SetCameraPos(effectLayer, pos);
    SceneLayer_SetCameraTarget(effectLayer, target);
    SceneLayer_SetCameraPos(layer14, pos);
    SceneLayer_SetCameraTarget(layer14, target);
    VEC3 skyVec(0.0f, 0.0f, 0.0f);
    SceneLayer_SetCameraPos(skyLayer, skyVec);
    skyVec = target - pos;
    SceneLayer_SetCameraTarget(skyLayer, skyVec);
    RaceRankingHud_Draw(self->hud->rankingHud);
}
}
#pragma cplusplus reset
