/* game/menu/save_save_load_task__8011A734.c: CSaveLoadTask_ExecCreate. Belongs to game/menu/save_save_load_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011A734 size 0x1F0 proven: mode 3: SaveDataManager_StartCreate with banner and icon */
#include "wb/menu.h"

extern u8 *gGameData;
extern u8 *gFontMgr;
extern u8 *g_sceneManager;
extern void *gSaveDataManager;
extern CPadErrTask *gPadErrTask;
void *GameData_GetSlot(void *gameData, s32 slot);
void GameData_ClearSlot(void *gameData, s32 slot);
void SaveDataManager_StartCreate(void *manager, void *data, u32 size);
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

/* Creates the save file with all five save slots (0x3200 bytes). After an error the player chooses between
 * going on without saving and deleting the bad file, after which creating is tried again. */
void CSaveLoadTask_ExecCreate(SaveLoadTask *self) {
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
        SaveDataManager_StartCreate(gSaveDataManager, GameData_GetSlot(gGameData, 0), 0x3200);
        self->step = 1;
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
        result = CErrorWindow_Exec(gPadErrTask->window, 0);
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
    /* wait until the file is deleted, then create it again */
    case 3:
        SaveDataManager_Update(gSaveDataManager);
        self->status = SaveDataManager_GetStatus(gSaveDataManager);
        if (self->status == 2) {
            self->step = 0;
        } else if (self->status > 2) {
            self->step = 2;
            CSaveLoadTask_SetError(self, SaveDataManager_GetErrorKind(gSaveDataManager));
            self->hasError = 1;
        }
        break;
    }
}
