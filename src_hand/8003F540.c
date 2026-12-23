#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct RaceHudView { u8 unk0[0x74]; void *titleHud; } RaceHudView;
typedef struct CameraAreaView { u8 unk0[0x3C]; s32 areaNo; u8 unk40[4]; s16 areaKind; } CameraAreaView;
typedef struct ManagerView { u8 unk0[0x108]; u8 skipDrawOnce; u8 unk109[0xC]; u8 showAreaDebug; } ManagerView;
extern SceneManager *g_sceneManager;
extern DebugFont *g_debugFont;
#pragma pool_strings on
SceneLayer *SceneManager_GetLayer(SceneManager *manager, s32 index);
void RaceCamera_ApplyToLayers(RaceCamera *camera, SceneLayer *a, SceneLayer *b, SceneLayer *c, SceneLayer *d, SceneLayer *e);
void RaceManager_DrawResult(RaceManager *self);
void RaceManager_DrawVsIntro(RaceManager *self);
void RaceManager_DrawStartCamera(RaceManager *self);
void RaceManager_DrawTutorialMessage(RaceManager *self);
void RaceManager_DrawTutorialClear(RaceManager *self);
void RaceManager_DrawRace(RaceManager *self);
void Stage_Draw(void *stage, SceneLayer *stageLayer, SceneLayer *skyLayer, SceneLayer *effectLayer);
void RaceTitleHud_Draw(void *hud);
s16 *Stage_GetAreaVisibleList(void *stage, s32 area, s16 kind);
s32 sprintf(char *out, const char *format, ...);
char *strcat(char *out, const char *text);
void DebugFont_Printf(DebugFont *font, u32 color, f32 x, f32 y, const char *format, ...);

static inline void DrawStageIntro(RaceManager *self) {
    SceneLayer *skyLayer;
    SceneLayer *stageLayer;
    SceneLayer *effectLayer;

    SceneManager_GetLayer(g_sceneManager, 10);
    skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
    stageLayer = SceneManager_GetLayer(g_sceneManager, 6);
    effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
    Stage_Draw(self->stage, stageLayer, skyLayer, effectLayer);
    RaceTitleHud_Draw(((RaceHudView *)self->hud)->titleHud);
    {
        SceneLayer *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
        SceneLayer *stageLayer2 = SceneManager_GetLayer(g_sceneManager, 6);
        SceneLayer *skyLayer2 = SceneManager_GetLayer(g_sceneManager, 2);
        SceneLayer *effectLayer2 = SceneManager_GetLayer(g_sceneManager, 20);
        SceneLayer *lastLayer = SceneManager_GetLayer(g_sceneManager, 14);

        RaceCamera_ApplyToLayers(self->cameras[0], mainLayer, stageLayer2, skyLayer2, effectLayer2, lastLayer);
    }
}

/* Draws the race with the drawing function that belongs to the state of the race. With the debug switch on, it
 * also prints which areas of the course are visible. */
void RaceManager_Draw(RaceManager *self) {
    /* Leave out one frame, for example after a restart. */
    if (((ManagerView *)self)->skipDrawOnce) {
        ((ManagerView *)self)->skipDrawOnce = 0;
        return;
    }
    switch (self->state) {
    /* 9 result, 1 stage intro, 2 VS intro, 3 start camera, 10 tutorial message, 11 tutorial step cleared. */
    case 9:
        RaceManager_DrawResult(self);
        break;
    case 1:
        DrawStageIntro(self);
        break;
    case 2:
        RaceManager_DrawVsIntro(self);
        break;
    case 3:
        RaceManager_DrawStartCamera(self);
        break;
    case 10:
        RaceManager_DrawTutorialMessage(self);
        break;
    case 11:
        RaceManager_DrawTutorialClear(self);
        break;
    default:
        RaceManager_DrawRace(self);
        break;
    }
    if (((ManagerView *)self)->showAreaDebug) {
        char number[0x80];
        char text[0x200];
        CameraAreaView *camera = self->cameras[0]->current;
        s32 area = camera->areaNo;
        s16 *list = Stage_GetAreaVisibleList(self->stage, area, camera->areaKind);
        s32 i;

        /* Print a text such as "Area:2[ 3 4 15 1]"; numbers are shown counted from 1. */
        sprintf(text, "Area:%d[", area + 1);
        for (i = 0; i < 30; i++) {
            if (list[i] >= 0) {
                sprintf(number, " %d", list[i] + 1);
                strcat(text, number);
            }
        }
        strcat(text, "]");
        DebugFont_Printf(g_debugFont, -1, 4.0f, 18.0f, text);
    }
}
