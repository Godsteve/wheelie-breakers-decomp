extern SoundManager *gSoundManager;
extern void *g_sceneManager;
extern void *gPadErrTask;
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 a);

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
