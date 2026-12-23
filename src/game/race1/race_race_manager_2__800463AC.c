/* game/race1/race_race_manager_2__800463AC.c: RaceManager_DrawRace. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800463AC size 0x194 tested: live test: Code: it is the default case of RaceManager_Draw. Live in state 6: switched off, the whole picture goes blank. The name is still used by 80045AF0, which is the draw of state 9 (result). Ren */
#include "wb/race1.h"

typedef struct Shot { u8 unk0[0x140]; } Shot;
typedef struct SceneLayerView { u8 unk0[0xF8]; s32 clearCount; } SceneLayerView;
void Shot_DrawModel(Shot *shot, void *layer);
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void Stage_Draw(Stage *stage, void *farLayer, void *skyLayer, void *effectLayer);
typedef struct Racer Racer;
void Racer_Draw(Racer *racer, void *mainLayer, void *effectLayer, void *shadowLayer);
void DebugMenu_Draw(void *menu);
void RaceHud_Draw(void *hud, void *layer);

/* Draws the race: course, racers, projectiles, display and, if open, the debug menu. */
void RaceManager_DrawRace(RaceManager *self) {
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

        for (i = 0; i < 50; i++) {
            Shot_DrawModel((Shot *)self->shots + i, effectLayer);
        }
    }
    RaceHud_Draw(self->hud, SceneManager_GetLayer(g_sceneManager, 18));
    if (self->debugCamera != NULL) {
        DebugMenu_Draw(self->debugCamera);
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
