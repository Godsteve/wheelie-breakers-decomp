extern SoundManager *gSoundManager;
extern void *g_sceneManager;
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 a);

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
