/* game/race1/race_race_manager_2__80042630.c: RaceManager_UpdateStageIntro. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80042630 size 0x264 tested: state 1 handler: stage fly-over before the race | live: off: state stays 1 */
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
void SceneLayer_SetFovy(void *layer, f32 fovy);
void RaceCamera_Update(void *camera);
void RaceCamera_RequestMode(void *camera, s32 mode);
void RaceCamera_SetFovy(void *camera, f32 fovy);
void RaceTitleHud_SetVisible(void *hud, s32 visible);
void RaceManager_StartRace(RaceManager *self);
void RaceManager_StartStartCamera(RaceManager *self);
void RaceManager_StartVsIntro(RaceManager *self);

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

/* Runs the camera flight over the course before the race. It ends when its time is over or when the A button is
 * pressed. */
void RaceManager_UpdateStageIntro(RaceManager *self) {
    s32 finished = 0;

    /* 0x800 = A button. Mode 3 (time attack) fades out for 20 frames first. */
    if (Pad_IsTrigAny(g_padManager, 0x800)) {
        if (self->setup->mode == 3) {
            if (!self->fading) {
                StartFade(self, 0, 20);
                self->timer = 20;
            }
        } else {
            finished = 1;
        }
    }
    RaceCamera_Update(self->cameras[0]);
    /* The flight ends by itself when the time has run out. */
    self->timer--;
    if (self->timer < 0) {
        if (self->setup->mode == 3) {
            if (self->fading) {
                finished = 1;
            } else {
                StartFade(self, 0, 20);
                self->timer = 20;
            }
        } else {
            finished = 1;
        }
    }
    /* What comes next: time attack starts at once, sub mode 2 shows the start camera, all others the VS intro. */
    if (finished) {
        void *mainLayer;
        void *farLayer;
        void *effectLayer;
        void *skyLayer;
        s32 i;

        if (self->setup->mode == 3) {
            RaceManager_StartRace(self);
        } else if (self->setup->subMode == 2) {
            RaceManager_StartStartCamera(self);
        } else {
            RaceManager_StartVsIntro(self);
        }
        /* Hide the title and go back to the normal field of view of 75 degrees. */
        RaceTitleHud_SetVisible(self->hud->part74, 0);
        mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
        farLayer = SceneManager_GetLayer(g_sceneManager, 6);
        effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
        skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
        SceneLayer_SetFovy(mainLayer, 75.0f);
        SceneLayer_SetFovy(farLayer, 75.0f);
        SceneLayer_SetFovy(effectLayer, 75.0f);
        SceneLayer_SetFovy(skyLayer, 75.0f);
        RaceCamera_RequestMode(self->cameras[0], 0);
        RaceCamera_Update(self->cameras[0]);
        for (i = 0; i < self->cameraCount; i++) {
            RaceCamera_SetFovy(self->cameras[i], 75.0f);
        }
    }
}
