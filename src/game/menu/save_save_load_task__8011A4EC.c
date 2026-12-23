/* game/menu/save_save_load_task__8011A4EC.c: CSaveLoadTask_ExecLoad. Belongs to game/menu/save_save_load_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011A4EC size 0x248 proven: mode 2: SaveDataManager_Exists and StartLoad, clears 5 blocks through 8009639C */
#include "wb/menu.h"

extern u8 *gGameData;
extern u8 *gFontMgr;
extern u8 *g_sceneManager;
extern void *gSaveDataManager;
extern CPadErrTask *gPadErrTask;
void *GameData_GetSlot(void *gameData, s32 slot);
void GameData_ClearSlot(void *gameData, s32 slot);
s32 SaveDataManager_Exists(void *manager);
void SaveDataManager_StartLoad(void *manager, void *data, u32 size);
void SaveDataManager_StartDelete(void *manager);
void SaveDataManager_Update(void *manager);
s32 SaveDataManager_GetStatus(void *manager);
s32 SaveDataManager_GetErrorKind(void *manager);
s32 CErrorWindow_Exec(CErrorWindow *window, s32 pad);

typedef struct SaveLoadTask {
    CLwTask base;
    u8 unk14[4];
    u8 isDone;          /* 0x18 */
    u8 hasError;        /* 0x19 */
    u8 unk1A[0xA];
    s32 status;         /* 0x24 */
    u8 isError;         /* 0x28 */
    u8 savedFontFlag;   /* 0x29 */
    u8 savedSceneFlag;  /* 0x2A */
    s32 step;           /* 0x2C */
} SaveLoadTask;

void CSaveLoadTask_SetError(SaveLoadTask *self, s32 errorKind);

/* Loads all five save slots (0x3200 bytes). When there is no save file, the slots are cleared. After an error
 * the player chooses between going on without saving and deleting the bad file. */
void CSaveLoadTask_ExecLoad(SaveLoadTask *self) {
    s32 result;
    s32 i;

    /* saving is switched off */
    if (gGameData[0x7B34]) {
        self->isDone = 1;
        return;
    }
    switch (self->step) {
    /* start */
    case 0:
        if (SaveDataManager_Exists(gSaveDataManager)) {
            SaveDataManager_StartLoad(gSaveDataManager, GameData_GetSlot(gGameData, 0), 0x3200);
            self->step = 1;
        } else {
            for (i = 0; i < 5; i++) {
                GameData_ClearSlot(gGameData, i);
            }
            self->isDone = 1;
        }
        break;
    /* wait for the end: status 2 is success, above 2 an error */
    case 1:
        SaveDataManager_Update(gSaveDataManager);
        self->status = SaveDataManager_GetStatus(gSaveDataManager);
        if (self->status == 2) {
            self->isDone = 1;
        } else if (self->status > 2) {
            self->step = 2;
            CSaveLoadTask_SetError(self, SaveDataManager_GetErrorKind(gSaveDataManager));
            self->hasError = 1;
        }
        break;
    /* the error window is open */
    case 2:
        /* a controller error used the window: put the save message back */
        if (self->isError) {
            self->isError = 0;
            CSaveLoadTask_SetError(self, SaveDataManager_GetErrorKind(gSaveDataManager));
        }
        result = CErrorWindow_Exec(gPadErrTask->window, *(s32 *)(gGameData + 0x7B38));
        if (result == 1) {
            /* go on without saving */
            gGameData[0x7B34] = 1;
            for (i = 0; i < 5; i++) {
                GameData_ClearSlot(gGameData, i);
            }
            self->isDone = 1;
            gFontMgr[0x43808] = self->savedFontFlag;
            g_sceneManager[0x33] = self->savedSceneFlag;
        /* delete the save file */
        } else if (result == 2) {
            SaveDataManager_StartDelete(gSaveDataManager);
            self->step = 3;
        }
        break;
    /* wait until the file is deleted, then start with empty slots */
    case 3:
        SaveDataManager_Update(gSaveDataManager);
        self->status = SaveDataManager_GetStatus(gSaveDataManager);
        if (self->status == 2) {
            for (i = 0; i < 5; i++) {
                GameData_ClearSlot(gGameData, i);
            }
            self->isDone = 1;
        } else if (self->status > 2) {
            self->step = 2;
            CSaveLoadTask_SetError(self, SaveDataManager_GetErrorKind(gSaveDataManager));
            self->hasError = 1;
        }
        break;
    }
}
