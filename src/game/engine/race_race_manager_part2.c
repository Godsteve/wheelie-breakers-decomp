/* game/engine/race_race_manager_part2.c  0x8003F2DC-0x8003F89C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void RaceCamera_ApplyToLayers(RaceCamera *camera, SceneLayer *a, SceneLayer *b, SceneLayer *c, SceneLayer *d, SceneLayer *e);
void RaceCamera_UpdateFinal(RaceCamera *camera);
void RaceManager_CheckPause(RaceManager *self, s32 checkButtons, s32 checkErrors);
s32 RaceManager_GetRacer(RaceManager *self, s32 arg1);
s32 RaceManager_GetRacerByRank(RaceManager *self, s32 arg1);
void RaceManager_UpdateDisplay(RaceManager *self);
void RaceManager_UpdateErrorPause(RaceManager *self);
void RaceManager_UpdateFade(RaceManager *self);
s32 RaceRanking_GetRacerAtPlace(s32 arg0, s32 arg1);
void Racer_UpdateDisplay(Racer *racer);
void Racer_UpdateFadeAlpha(Racer *racer);
SceneLayer *SceneManager_GetLayer(SceneManager *manager, s32 index);
void Shot_CalcEffect(void *shot);
void SoundManager_PauseAll(void *manager);
extern void *gSoundManager;
extern SceneManager *g_sceneManager;

/* 8003F2DC size 0x88 tested: live test: 0 calls while HOME was opened and closed (repeated live). The code calls RaceManager_CheckPause(self,0,1), which checks only for a missing Wii Remote or extension. System_MainLoop has a sep */
/* Holds the race while an error message is shown (for example for a missing Wii Remote): stops the sounds and
 * the animations of the scenes. */
void RaceManager_UpdateErrorPause(RaceManager *self) {
    /* State 6 = race: look for a pause request too, so that the pause menu can open afterwards. */
    if (self->state == 6) {
        RaceManager_CheckPause(self, 0, 1);
    }
    /* unk31A notes that the error pause is active. */
    self->unk31A[0] = 1;
    if (!self->pausedSound) {
        SoundManager_PauseAll(gSoundManager);
        self->pausedSound = 1;
    }
    if (!self->paused) {
        self->paused = 1;
        g_sceneManager->calcEnabled = 0;
    }
}

/* 8003F364 size 0x17C proven: racers and stage display update */
/* Prepares the picture after the race logic: final camera step, cameras to their scene layers, then racers and
 * projectiles. */
void RaceManager_UpdateDisplay(RaceManager *self) {
    s32 j;
    s32 applyCameras;
    s32 i;

    applyCameras = 1;
    switch (self->state) {
    /* The intro states, the result and the tutorial messages set the camera themselves. */
    case 1:
    case 2:
    case 3:
    case 9:
    case 10:
    case 11:
        applyCameras = 0;
        break;
    /* In the race and in the pause the back camera is moved here. */
    case 6:
    case 7:
        for (i = 0; i < self->viewCount; i++) {
            RaceCamera_UpdateFinal(self->cameras[i]);
        }
        break;
    case 8:
        break;
    }
    if (applyCameras) {
        {
            s32 i;

            {
                s16 i;

                {
                    s32 i;

                    {
                        s32 i;

                        for (i = 0; i < self->viewCount; i++) {
                            /* Each view (split screen) has its own set of five layers. */
                            SceneLayer *mainLayer = SceneManager_GetLayer(g_sceneManager, i + 10);
                            SceneLayer *stageLayer = SceneManager_GetLayer(g_sceneManager, i + 6);
                            SceneLayer *skyLayer = SceneManager_GetLayer(g_sceneManager, i + 2);
                            SceneLayer *effectLayer = SceneManager_GetLayer(g_sceneManager, i + 20);
                            SceneLayer *lastLayer = SceneManager_GetLayer(g_sceneManager, i + 14);

                            if (self->unk114[0]) {
                                RaceCamera_ApplyToLayers(self->cameras[i], mainLayer, stageLayer, skyLayer, effectLayer, lastLayer);
                            }
                        }
                    }
                }
            }
        }
    }
    {
        s32 j;

        for (j = 0; j < self->racerCount; j++) {
            /* Racers. */
            Racer_UpdateDisplay(self->racers[j]);
        }
    }
    {
        s32 j;

        {
            s32 j;

            {
                s32 j;

                for (j = 0; j < 50; j++) {
                    /* The 50 places for projectiles. */
                    Shot_CalcEffect((u8 *)self->projectiles + j * 0x140);
                }
            }
        }
    }
}

/* 8003F4E0 size 0x60 proven: counts 2D4/2D8, writes fade alpha 2DC */
/* Updates the transparency of all racers who are retiring. */
void RaceManager_UpdateFade(RaceManager *self) {
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        Racer_UpdateFadeAlpha(self->racers[i]);
    }
}

/* 8003F540 size 0x218 proven: draws racers and stage, debug text "Area:%d[" */
#pragma push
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
#pragma pop

/* 8003F758 size 0xDC proven: effects of racers and projectiles */
typedef struct Shot { u8 data[0x140]; } Shot;
void Stage_DrawLensFlare(void *stage);
void Racer_DrawEffects(Racer *racer);
void Shot_DrawEffect(Shot *shot);

/* Puts the effects of the race into the draw list: lens flare, racers and projectiles. */
void RaceManager_DrawEffects(RaceManager *self) {
    s32 i;
    s32 visible;

    /* Leave out one frame when asked to. */
    if (self->unkFD[0xB]) {
        self->unkFD[0xB] = 0;
        return;
    }
    visible = 1;
    switch (self->state) {
    /* No effects in the stage intro, in tutorial messages and at the end. */
    case 1:
    case 10:
    case 15:
        visible = 0;
        break;
    }
    if (visible) {
        Stage_DrawLensFlare(self->stage);
        for (i = 0; i < self->racerCount; i++) {
            Racer_DrawEffects(self->racers[i]);
        }
        for (i = 0; i < 50; i++) {
            Shot_DrawEffect(&((Shot *)self->projectiles)[i]);
        }
    }
}

/* 8003F834 size 0x10 proven: racers[index] */
s32 RaceManager_GetRacer(RaceManager *self, s32 arg1) {
    return (s32) self->racers[arg1];
}

/* 8003F844 size 0x58 proven: Ranking lookup, then racers[] */
s32 RaceManager_GetRacerByRank(RaceManager *self, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= (s32) self->racerCount)) {
        return 0;
    }
    return (s32) self->racers[RaceRanking_GetRacerAtPlace((s32) self->ranking, arg1)];
}
