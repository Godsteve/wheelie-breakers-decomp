/* game/race1/race_race_manager_2_part9.c  0x80046FAC-0x80047204. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void CPadErrTask_SetNeedConnect(s32 arg0, s32 arg1, s8 arg2);
void RaceManager_BeginFinishFade(RaceManager *self);
void RaceManager_BeginReplayFade(RaceManager *self, s32 frames);
void Racer_SetAutoDrive(void *arg0, s32 arg1);
void Racer_SetFlags(void *arg0, s32 arg1);
void Racer_StopSounds(void *arg0);
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 a);
void SceneManager_SetFadeEnabled(void *arg0, s8 arg1);
void SoundManager_StopCategory(SoundManager *self, s32 arg1, s32 arg2);
extern void *gPadErrTask;
extern SoundManager *gSoundManager;
extern void *g_sceneManager;

/* 80046FAC size 0x108 tested: starts fade with next state finish | live: result menu Exit with it off: stays in state 9, no fade */
/* Starts leaving the race: stops the bikes and sounds and fades to black in 30 frames. */
void RaceManager_BeginFinishFade(RaceManager *self) {
    void *scene;
    s32 fadeType;
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        /* Flag 4 stops the racers. */
        Racer_SetFlags(self->racers[i], 4);
        Racer_StopSounds(self->racers[i]);
    }
    /* Fade out three groups of sounds; the last number is probably the length of the fade. */
    SoundManager_StopCategory(gSoundManager, 2, 10);
    SoundManager_StopCategory(gSoundManager, 4, 30);
    SoundManager_StopCategory(gSoundManager, 5, 10);
    fadeType = 0;
    /* Fade type 0 goes from the picture (alpha 0) to black. */
    self->fading = 1;
    self->fadeType = fadeType;
    self->fadeLength = 30;
    self->fadeFrame = 0;
    if (self->fadeType == 0) {
        self->unk2DC[0] = 0;
    } else {
        self->unk2DC[0] = 255;
    }
    scene = g_sceneManager;
    SceneManager_SetFadeEnabled(scene, 1);
    SceneManager_SetFadeColor(scene, 0, 0, 0, self->unk2DC[0]);
    /* State 14 = fading out, 15 = the end that follows. */
    self->state = 14;
    self->stateBeforePause = 14;
    self->voiceEnabled = 0;
    self->nextState = 15;
}

/* 800470B4 size 0x150 tested: starts fade with next state replay | live: result menu Replay with it off: stays in state 9, no fade */
/* Starts the replay: hands all racers over to the automatic driver, stops the sounds and fades to black in the
 * given number of frames. */
void RaceManager_BeginReplayFade(RaceManager *self, s32 frames) {
    void *scene;
    s32 fadeType;
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        Racer_SetAutoDrive(self->racers[i], 1);
        Racer_StopSounds(self->racers[i]);
    }
    /* Fade out three groups of sounds; the last number is probably the length of the fade. */
    SoundManager_StopCategory(gSoundManager, 2, 10);
    SoundManager_StopCategory(gSoundManager, 4, 30);
    SoundManager_StopCategory(gSoundManager, 5, 10);
    fadeType = 0;
    /* Fade type 0 goes from the picture (alpha 0) to black. */
    self->fading = 1;
    self->fadeType = fadeType;
    self->fadeLength = frames;
    self->fadeFrame = 0;
    if (self->fadeType == 0) {
        self->unk2DC[0] = 0;
    } else {
        self->unk2DC[0] = 255;
    }
    scene = g_sceneManager;
    SceneManager_SetFadeEnabled(scene, 1);
    SceneManager_SetFadeColor(scene, 0, 0, 0, self->unk2DC[0]);
    self->state = 14;
    self->voiceEnabled = 0;
    /* State 14 = fading out; 17 = the replay comes next. */
    self->nextState = 17;
    if (gPadErrTask != NULL) {
        for (i = 0; i < self->humanCount; i++) {
            /* The replay runs without pads, so a lost pad is no error any more. */
            CPadErrTask_SetNeedConnect(gPadErrTask, self->setup->racers[i].padNo, 0);
        }
    }
}
