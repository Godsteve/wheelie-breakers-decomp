/* game/race1/race_race_manager_2__800434BC.c: RaceManager_UpdateTutorialClear. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800434BC size 0x204 tested: advances tutorial step +0x100 after a cleared step | live: off: state stays 11 and step 0; on again: goes on */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern void *g_padManager;
extern void *g_sceneManager;
s32 Pad_IsTrigAny(void *padManager, u32 buttons);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneManager_SetFadeEnabled(void *sceneManager, s32 enabled);
void SceneManager_SetFadeColor(void *sceneManager, u8 red, u8 green, u8 blue, u8 alpha);
void RaceCollision_Clear(void *collision);
void RaceCollision_Resolve(void *collision);
void Racer_Update(void *racer, void *collision, s32 a, s32 b);
void RaceCamera_Update(void *camera);
void RaceHud_Update(void *hud);
void RaceClearedHud_SetVisible(void *hud, s32 visible);
s32 *TutorialData_GetLesson(void *tutorialData, s32 lesson);
void RaceManager_BeginFinishFade(RaceManager *self);
void RaceManager_ResetRace(RaceManager *self);
void RaceManager_SetupTutorialStep(RaceManager *self);

static inline void StartFade(RaceManager *self, s32 type, s32 length) {
    void *sceneManager;

    self->fading = 1;
    self->fadeType = type;
    self->fadeLength = length;
    self->fadeFrame = 0;
    if (self->fadeType == 0) {
        self->unk2DC[0] = 0;
    } else {
        self->unk2DC[0] = 255;
    }
    sceneManager = g_sceneManager;
    SceneManager_SetFadeEnabled(sceneManager, 1);
    SceneManager_SetFadeColor(sceneManager, 0, 0, 0, self->unk2DC[0]);
}

/* Runs the race world while "cleared" is shown after a tutorial step, then goes on to the next step or ends the
 * lesson. */
void RaceManager_UpdateTutorialClear(RaceManager *self) {
    s32 i;

    RaceCollision_Clear(self->collision);
    for (i = 0; i < self->racerCount; i++) {
        Racer_Update(self->racers[i], self->collision, 0, 1);
    }
    RaceCollision_Resolve(self->collision);
    for (i = 0; i < self->cameraCount; i++) {
        RaceCamera_Update(self->cameras[i]);
    }
    RaceHud_Update(self->hud);
    if (!self->fading) {
        self->timer--;
        /* A button or time over: fade out in 30 frames. */
        if (Pad_IsTrigAny(g_padManager, 0x800) || self->timer <= 0) {
            StartFade(self, 0, 30);
        }
    } else if (self->fadeFrame == self->fadeLength) {
        s32 stepCount;

        RaceClearedHud_SetVisible(self->hud->part80, 0);
        /* The screen is dark: take the next step. */
        self->tutorialStep++;
        stepCount = *TutorialData_GetLesson(self->res->tutorialData, self->setup->tutorialLesson);
        /* That was the last step of the lesson: leave. */
        if (stepCount == self->tutorialStep) {
            self->result = 0;
            RaceManager_BeginFinishFade(self);
        } else {
            /* Otherwise set up the next step and fade in again. */
            RaceManager_ResetRace(self);
            RaceManager_SetupTutorialStep(self);
            StartFade(self, 1, 30);
        }
    }
}
