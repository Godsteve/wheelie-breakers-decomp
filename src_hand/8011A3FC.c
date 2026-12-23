extern void *gSaveDataManager;
extern u8 *gGameData;

/* Saves all five save slots (0x3200 bytes) without a choice for the player when it fails. result is 1 after an
 * error. */
void CSaveLoadTask_ExecSavePlain(CSaveLoadTask *self) {
    if (gGameData[0x7B34] != 0) {       /* saving is switched off */
        /* nothing is left to be saved */
        gGameData[0x7B35] = 0;
        self->done = 1;
        return;
    }
    switch (self->step) {
    /* start */
    case 0:
        SaveDataManager_StartSave(gSaveDataManager, GameData_GetSlot(gGameData, 0), 0x3200);
        gGameData[0x7B35] = 0;
        self->step = 1;
        break;
    /* wait for the end: status 2 is success, above 2 an error */
    case 1:
        SaveDataManager_Update(gSaveDataManager);
        self->status = SaveDataManager_GetStatus(gSaveDataManager);
        if (self->status == 2) {
            self->done = 1;
        } else if (self->status > 2) {
            self->step = 2;
            CSaveLoadTask_SetError(self, SaveDataManager_GetErrorKind(gSaveDataManager));
            self->result = 1;
        }
        break;
    /* after an error nothing more happens here */
    case 2:
        break;
    }
}
