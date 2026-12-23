extern SoundManager *gSoundManager;

/* Shuts down the sound library and deletes the sound manager. The global object is used, not self. */
void SoundManager_Destroy(SoundManager *self) {
    SoundManager *manager = gSoundManager;

    if (manager != NULL) {
        if (manager != NULL) {
            Sdy_Reset();
            __dl__FPv(manager);
        }
        gSoundManager = NULL;
    }
}
