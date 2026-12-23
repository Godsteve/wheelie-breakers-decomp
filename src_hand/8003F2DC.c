extern void *gSoundManager;
extern SceneManager *g_sceneManager;
void RaceManager_CheckPause(RaceManager *self, s32 checkButtons, s32 checkErrors);
void SoundManager_PauseAll(void *manager);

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
