extern void *gSaveDataManager;
extern void *gSoundManager;
extern u8 *g_homeButton;
s32 SaveDataManager_GetStatus(void *manager);
void SoundManager_StopAll(void *manager);
void SoundManager_Destroy(void *manager);
void VISetBlack(s32 black);
void OSRestart(u32 resetCode);
void OSReturnToMenu(void);
void OSShutdownSystem(void);
void OSReturnToDataManager(void);

/* Carries out a requested exit step by step over several frames: wait for the save data, stop the sound, then
 * reset, return to the menu or switch off. */
void System_ProcessExit(GameSystem *self) {
    s32 status;
    s32 ready;

    if (self->exitDisabled) {
        return;
    }
    ready = 0;
    switch (self->exitPhase) {
    case 0:
        break;
    case 1:
        if (gSaveDataManager != NULL) {
            status = SaveDataManager_GetStatus(gSaveDataManager);
            /* Phase 1: go on only when the save data manager has status 0 or 2, so the save is not cut off. */
            if (status == 0 || status == 2) {
                g_homeButton[0x64] = 0;
                SoundManager_StopAll(gSoundManager);
                /* Make the screen black before the sound system is taken down. */
                VISetBlack(1);
                self->exitPhase = 2;
            }
        }
        break;
    case 2:
        SoundManager_Destroy(gSoundManager);
        self->exitPhase = 3;
        break;
    case 3:
        ready = 1;
        break;
    }
    if (ready) {
        /* 0 restart, 1 Wii menu, 2 power off, 3 data management screen. */
        switch (self->exitMode) {
        case 0:
            OSRestart(0);
            break;
        case 1:
            OSReturnToMenu();
            break;
        case 2:
            OSShutdownSystem();
            break;
        case 3:
            OSReturnToDataManager();
            break;
        }
    }
}
