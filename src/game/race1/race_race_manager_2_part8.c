/* game/race1/race_race_manager_2_part8.c  0x80046540-0x80046818. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 80046540 size 0x16C tested: live test: By code: only state 10, whose update function is RaceManager_UpdateTutorialMessage. By the same rule 800466AC (state 11, RaceManager_UpdateTutorialClear) should be RaceManager_DrawTutorialC */
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void Stage_Draw(Stage *stage, void *farLayer, void *skyLayer, void *effectLayer);
typedef struct Racer Racer;
void Racer_Draw(Racer *racer, void *mainLayer, void *effectLayer, void *shadowLayer);
void RaceCamera_ApplyToLayers(void *camera, void *mainLayer, void *farLayer, void *skyLayer, void *effectLayer, void *shadowLayer);
void RaceHud_Draw(void *hud, void *layer);

/* Draws the race while a tutorial message is shown: course, racers, then the cameras for each view, then the
 * display. */
void RaceManager_DrawTutorialMessage(RaceManager *self) {
    /* Layers of the first view; the models are added only to them. */
    void *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
    void *farLayer = SceneManager_GetLayer(g_sceneManager, 6);
    void *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
    void *effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
    void *shadowLayer = SceneManager_GetLayer(g_sceneManager, 14);
    s32 i;

    Stage_Draw(self->stage, farLayer, skyLayer, effectLayer);
    for (i = 0; i < self->racerCount; i++) {
        Racer_Draw(self->racers[i], mainLayer, effectLayer, shadowLayer);
    }
    {
        s32 i;

        for (i = 0; i < self->cameraCount; i++) {
            void *mainLayer = SceneManager_GetLayer(g_sceneManager, i + 10);
            void *farLayer = SceneManager_GetLayer(g_sceneManager, i + 6);
            void *skyLayer = SceneManager_GetLayer(g_sceneManager, i + 2);
            void *effectLayer = SceneManager_GetLayer(g_sceneManager, i + 20);
            void *shadowLayer = SceneManager_GetLayer(g_sceneManager, i + 14);

            /* The cameras are applied here, because RaceManager_UpdateDisplay leaves them out in this state. */
            if (self->unk114[0]) {
                RaceCamera_ApplyToLayers(self->cameras[i], mainLayer, farLayer, skyLayer, effectLayer, shadowLayer);
            }
        }
    }
    RaceHud_Draw(self->hud, SceneManager_GetLayer(g_sceneManager, 18));
}

/* 800466AC size 0x16C tested: live test: Code: it is called only for state 11, whose update is RaceManager_UpdateTutorialClear. I did not repeat the live test. | was RaceManager_DrawFinish */
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void Stage_Draw(Stage *stage, void *farLayer, void *skyLayer, void *effectLayer);
typedef struct Racer Racer;
void Racer_Draw(Racer *racer, void *mainLayer, void *effectLayer, void *shadowLayer);
void RaceCamera_ApplyToLayers(void *camera, void *mainLayer, void *farLayer, void *skyLayer, void *effectLayer, void *shadowLayer);
void RaceHud_Draw(void *hud, void *layer);

/* Draws the race while "cleared" is shown after a tutorial step. It does the same as
 * RaceManager_DrawTutorialMessage. */
void RaceManager_DrawTutorialClear(RaceManager *self) {
    /* Layers of the first view; the models are added only to them. */
    void *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
    void *farLayer = SceneManager_GetLayer(g_sceneManager, 6);
    void *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
    void *effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
    void *shadowLayer = SceneManager_GetLayer(g_sceneManager, 14);
    s32 i;

    Stage_Draw(self->stage, farLayer, skyLayer, effectLayer);
    for (i = 0; i < self->racerCount; i++) {
        Racer_Draw(self->racers[i], mainLayer, effectLayer, shadowLayer);
    }
    {
        s32 i;

        for (i = 0; i < self->cameraCount; i++) {
            void *mainLayer = SceneManager_GetLayer(g_sceneManager, i + 10);
            void *farLayer = SceneManager_GetLayer(g_sceneManager, i + 6);
            void *skyLayer = SceneManager_GetLayer(g_sceneManager, i + 2);
            void *effectLayer = SceneManager_GetLayer(g_sceneManager, i + 20);
            void *shadowLayer = SceneManager_GetLayer(g_sceneManager, i + 14);

            /* The cameras are applied here, because RaceManager_UpdateDisplay leaves them out in this state. */
            if (self->unk114[0]) {
                RaceCamera_ApplyToLayers(self->cameras[i], mainLayer, farLayer, skyLayer, effectLayer, shadowLayer);
            }
        }
    }
    RaceHud_Draw(self->hud, SceneManager_GetLayer(g_sceneManager, 18));
}
