/* game/race1/race_race_manager_2__800446EC.c: RaceManager_Finalize. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800446EC size 0x314 tested: deletes every sub object; called from the destructor path | live: off at leaving: sub objects are not freed */
#include "wb/race1.h"

typedef struct RaceManagerAnimView {
    u8 unk0[0x68];
    void *sceneAnim;     /* 0x68 */
    u8 unk6C[0x20];
    void *sceneResource; /* 0x8C */
} RaceManagerAnimView;
#define VIEW(self) ((RaceManagerAnimView *)(self))
extern void *g_sceneManager;
extern void *g_graphics;
typedef struct FontMgr { u8 unk0[0x43808]; u8 visible; } FontMgr;
extern FontMgr *gFontMgr;
void *Anm_dtor(void *self, s32 destroy);
void *G3dResource_dtor(void *self, s32 destroy);
void *Model_dtor(void *self, s32 destroy);
void *Motion_dtor(void *self, s32 destroy);
void *RaceAIData_dtor(void *self, s32 destroy);
void *RaceCamera_dtor(void *self, s32 destroy);
void *RaceCollision_dtor(void *self, s32 destroy);
void *RaceHud_dtor(void *self, s32 destroy);
void *RaceRanking_dtor(void *self, s32 destroy);
void *RaceVoice_dtor(void *self, s32 destroy);
void *Racer_dtor(void *self, s32 destroy);
void *ReplayRecorder_dtor(void *self, s32 destroy);
void *Stage_dtor(void *self, s16 destroy);
void *Shot_dtor(void *self, s32 destroy);
void __destroy_new_array(void *array, void *dtor);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneManager_SetFadeEnabled(void *sceneManager, s32 enabled);
void SceneManager_SetOutlineEnabled(void *sceneManager, s32 enabled);
void SceneManager_SetCaptureDraw(void *sceneManager, s32 draw, u8 param);
void SceneManager_SetPreDrawCallback(void *sceneManager, void *callback, void *param);
void SceneLayer_ClearFlags(void *layer, u32 flags);
void SceneLayer_SetFadeEnabled(void *layer, s32 enabled);
void SceneLayer_SetUseTwist(void *layer, s32 enabled);
void CLwGraphics_SetHalfRate(void *graphics, s32 enabled);
void CLwGraphics_SetClearColor(void *graphics, u8 red, u8 green, u8 blue);

void RaceManager_SetupViewports(RaceManager *self);

/* Frees everything the race has created and puts the shared settings of graphics and layers back, so that the
 * menus find them as usual. */
void RaceManager_Finalize(RaceManager *self) {
    s32 cameraCount = self->cameraCount;

    /* Go back to one full view before the display is taken down. */
    self->cameraCount = 1;
    RaceManager_SetupViewports(self);
    self->cameraCount = cameraCount;
    if (self->hud != NULL) {
        RaceHud_dtor(self->hud, 1);
        self->hud = NULL;
    }
    /* Collision and recording. */
    if (self->collision != NULL) {
        RaceCollision_dtor(self->collision, 1);
        self->collision = NULL;
    }
    if (self->recorder != NULL) {
        ReplayRecorder_dtor(self->recorder, 1);
        self->recorder = NULL;
    }
    if (self->ranking != NULL) {
        RaceRanking_dtor(self->ranking, 1);
        self->ranking = NULL;
    }
    if (self->stage != NULL) {
        Stage_dtor(self->stage, 1);
        self->stage = NULL;
    }
    {
    s32 i;
    /* Racers and cameras. */
    for (i = 0; i < 8; i++) {
        if (self->racers[i] != NULL) {
            Racer_dtor(self->racers[i], 1);
            self->racers[i] = NULL;
        }
    }
    }
    {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (self->cameras[i] != NULL) {
            RaceCamera_dtor(self->cameras[i], 1);
            self->cameras[i] = NULL;
        }
    }
    }
    if (self->collision != NULL) {
        RaceCollision_dtor(self->collision, 1);
        self->collision = NULL;
    }
    if (self->resource58 != NULL) {
        G3dResource_dtor(self->resource58, 1);
        self->resource58 = NULL;
    }
    if (self->resource5C != NULL) {
        G3dResource_dtor(self->resource5C, 1);
        self->resource5C = NULL;
    }
    /* Things used only by the intro scenes. */
    if (self->introModel != NULL) {
        Model_dtor(self->introModel, 1);
        self->introModel = NULL;
    }
    if (self->introAnim != NULL) {
        Motion_dtor(self->introAnim, 1);
        self->introAnim = NULL;
    }
    if (VIEW(self)->sceneAnim != NULL) {
        Anm_dtor(VIEW(self)->sceneAnim, 1);
        VIEW(self)->sceneAnim = NULL;
    }
    if (VIEW(self)->sceneResource != NULL) {
        G3dResource_dtor(VIEW(self)->sceneResource, 1);
        VIEW(self)->sceneResource = NULL;
    }
    /* Projectiles, voices and computer driver data. */
    if (self->shots != NULL) {
        __destroy_new_array(self->shots, Shot_dtor);
        self->shots = NULL;
    }
    if (self->voice != NULL) {
        RaceVoice_dtor(self->voice, 1);
        self->voice = NULL;
    }
    if (self->aiDifficulty != NULL) {
        RaceAIData_dtor(self->aiDifficulty, 1);
        self->aiDifficulty = NULL;
    }
    /* Undo the settings made for the race: callback, fades, outline, captured picture, frame rate and clear colour. */
    SceneManager_SetPreDrawCallback(g_sceneManager, NULL, NULL);
    SceneLayer_ClearFlags(SceneManager_GetLayer(g_sceneManager, 18), 0x20);
    gFontMgr->visible = 1;
    {
        s32 i;

        for (i = 0; i < 4; i++) {
            void *layer = SceneManager_GetLayer(g_sceneManager, i + 10);

            SceneLayer_SetFadeEnabled(layer, 0);
            SceneLayer_SetUseTwist(layer, 1);
        }
    }
    SceneManager_SetFadeEnabled(g_sceneManager, 0);
    SceneManager_SetOutlineEnabled(g_sceneManager, 0);
    SceneManager_SetCaptureDraw(g_sceneManager, 0, 0);
    CLwGraphics_SetHalfRate(g_graphics, 0);
    CLwGraphics_SetClearColor(g_graphics, 0, 0, 0);
}
