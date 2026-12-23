/* game/race1/race_race_manager_2_part6.c  0x80045AF0-0x80045D04. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 80045AF0 size 0x214 tested: live test: By code: RaceManager_Draw calls it only in state 9, and the same state in RaceManager_Update runs RaceManager_UpdateResultMenu. Normal racing (state 6) goes to the default case, 800463AC. I */
typedef struct Shot { u8 unk0[0x140]; } Shot;
typedef struct SceneLayerView { u8 unk0[0xF8]; s32 clearCount; } SceneLayerView;
void Shot_DrawModel(Shot *shot, void *layer);
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void Stage_Draw(Stage *stage, void *farLayer, void *skyLayer, void *effectLayer);
typedef struct Racer Racer;
void Racer_Draw(Racer *racer, void *mainLayer, void *effectLayer, void *shadowLayer);
void RaceCamera_ApplyToLayers(void *camera, void *mainLayer, void *farLayer, void *skyLayer, void *effectLayer, void *shadowLayer);
void RaceHud_Draw(void *hud, void *layer);

/* Draws the scene after the race: course, racers, projectiles and display. The cameras are applied here,
 * because RaceManager_UpdateDisplay leaves them out in this state. */
void RaceManager_DrawResult(RaceManager *self) {
    /* Layers of the first view; the models are added only to them. */
    void *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
    void *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
    void *farLayer = SceneManager_GetLayer(g_sceneManager, 6);
    void *effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
    void *shadowLayer = SceneManager_GetLayer(g_sceneManager, 14);
    s32 i;

    Stage_Draw(self->stage, farLayer, skyLayer, effectLayer);
    for (i = 0; i < self->racerCount; i++) {
        Racer_Draw(self->racers[i], mainLayer, effectLayer, shadowLayer);
    }
    {
        s32 i;

        for (i = 0; i < 50; i++) {
            Shot_DrawModel((Shot *)self->shots + i, effectLayer);
        }
    }
    RaceHud_Draw(self->hud, SceneManager_GetLayer(g_sceneManager, 18));
    {
        s32 i;

        for (i = 0; i < self->cameraCount; i++) {
            void *mainLayer = SceneManager_GetLayer(g_sceneManager, i + 10);
            void *skyLayer = SceneManager_GetLayer(g_sceneManager, i + 2);
            void *farLayer = SceneManager_GetLayer(g_sceneManager, i + 6);
            void *effectLayer = SceneManager_GetLayer(g_sceneManager, i + 20);
            void *shadowLayer = SceneManager_GetLayer(g_sceneManager, i + 14);

            /* Each view gets its camera. */
            if (self->unk114[0]) {
                RaceCamera_ApplyToLayers(self->cameras[i], mainLayer, farLayer, skyLayer, effectLayer, shadowLayer);
            }
        }
    }
    if (self->cameraCount > 1) {
        s32 i;

        for (i = 1; i < self->cameraCount; i++) {
            /* clearCount is the object count of the layer (+0xF8). It is raised by one for the other views, probably so that they do not count as empty. */
            ((SceneLayerView *)SceneManager_GetLayer(g_sceneManager, i + 10))->clearCount++;
            ((SceneLayerView *)SceneManager_GetLayer(g_sceneManager, i + 6))->clearCount++;
            ((SceneLayerView *)SceneManager_GetLayer(g_sceneManager, i + 2))->clearCount++;
            ((SceneLayerView *)SceneManager_GetLayer(g_sceneManager, i + 20))->clearCount++;
        }
    }
}
