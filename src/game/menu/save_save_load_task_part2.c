/* game/menu/save_save_load_task_part2.c  0x8011A13C-0x8011A4EC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CErrorWindow_Draw(CErrorWindow *self);
s32 CErrorWindow_Exec(s32, M2C_UNK);
M2C_UNK CPadErrTask_SetWatch(void *, s32, M2C_UNK);
s32 CSaveLoadTask_Draw(CSaveLoadTask *self);
s32 CSaveLoadTask_ExecChild(void);
void CSaveLoadTask_ExecSave(void *arg0);
void CSaveLoadTask_ExecSavePlain(CSaveLoadTask *self);
M2C_UNK CSaveLoadTask_SetError(void *, s32);
M2C_UNK GameData_ClearSlot(void *, s32);
void *GameData_GetActiveSlot(void *);
s32 GameData_GetSlot(void *, M2C_UNK);
M2C_UNK GameData_UpdatePlayTime(void *);
s32 SaveDataManager_GetErrorKind(s32);
s32 SaveDataManager_GetStatus(s32);
M2C_UNK SaveDataManager_StartDelete(s32);
M2C_UNK SaveDataManager_StartSave(s32, s32, M2C_UNK);
M2C_UNK SaveDataManager_Update(s32);
extern void *gDVDErrTask;
extern void *gFontMgr;
extern void *gGameData;
extern void *gPadErrTask;
extern s32 gSaveDataManager;
extern void *g_sceneManager;

/* 8011A13C size 0x38 proven: vtable slot +68 of RTTI class CSaveLoadTask */
s32 CSaveLoadTask_Draw(CSaveLoadTask *self) {
    if ((s32) self->unk20_[0] != 0) {
        CErrorWindow_Draw(M2C_FIELD(gPadErrTask, CErrorWindow **, 0x18));
    }
    return 0;
}

/* 8011A174 size 0x8 proven: vtable slot +70 of RTTI class CSaveLoadTask */
s32 CSaveLoadTask_ExecChild(void) {
    return 0;
}

/* 8011A17C size 0x280 tested: live test: Code: it never tests +7B35, only clears it. What it tests is whether saving is switched off (+7B34) and slot byte +870. ExecSavePlain is the variant without the slot check and the error dia */
void CSaveLoadTask_ExecSave(void *arg0) {
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r30;

    if ((s32) M2C_FIELD(gGameData, u8 *, 0x7B34) != 0) {
        M2C_FIELD(gGameData, s8 *, 0x7B35) = 0;
        M2C_FIELD(arg0, u8 *, 0x18) = 1U;
        return;
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2C);
    switch (temp_r0) {                              /* irregular */
    case 0:
        if ((s32) M2C_FIELD(GameData_GetActiveSlot(gGameData), u8 *, 0x870) != 0) {
            GameData_UpdatePlayTime(gGameData);
            SaveDataManager_StartSave(gSaveDataManager, GameData_GetSlot(gGameData, 0), 0x3200);
            M2C_FIELD(gGameData, s8 *, 0x7B35) = 0;
            M2C_FIELD(arg0, s32 *, 0x2C) = 1;
            CPadErrTask_SetWatch(gPadErrTask, M2C_FIELD(gGameData, s32 *, 0x7B38), 0);
        } else {
            M2C_FIELD(arg0, u8 *, 0x18) = 1U;
        }
        break;
    case 1:
        SaveDataManager_Update(gSaveDataManager);
        temp_r3 = SaveDataManager_GetStatus(gSaveDataManager);
        M2C_FIELD(arg0, s32 *, 0x24) = temp_r3;
        if (temp_r3 == 2) {
            M2C_FIELD(arg0, u8 *, 0x18) = 1U;
        } else if (temp_r3 > 2) {
            M2C_FIELD(arg0, s32 *, 0x2C) = 2;
            CSaveLoadTask_SetError(arg0, SaveDataManager_GetErrorKind(gSaveDataManager));
            M2C_FIELD(arg0, s8 *, 0x19) = 1;
            M2C_FIELD(gDVDErrTask, s8 *, 0x57) = 0;
        }
        break;
    case 2:
        if ((s32) M2C_FIELD(arg0, u8 *, 0x28) != 0) {
            M2C_FIELD(arg0, u8 *, 0x28) = 0U;
            CSaveLoadTask_SetError(arg0, SaveDataManager_GetErrorKind(gSaveDataManager));
        }
        temp_r3_2 = CErrorWindow_Exec(M2C_FIELD(gPadErrTask, s32 *, 0x18), 0);
        if (temp_r3_2 == 1) {
            var_r30 = 0;
            M2C_FIELD(gGameData, u8 *, 0x7B34) = 1U;
            do {
                GameData_ClearSlot(gGameData, var_r30);
                var_r30 += 1;
            } while (var_r30 < 5);
            M2C_FIELD(arg0, u8 *, 0x18) = 1U;
            M2C_FIELD(gDVDErrTask, s8 *, 0x57) = 1;
            M2C_FIELD(gFontMgr, u8 *, 0x43808) = (u8) M2C_FIELD(arg0, u8 *, 0x29);
            M2C_FIELD(g_sceneManager, u8 *, 0x33) = (u8) M2C_FIELD(arg0, u8 *, 0x2A);
        } else if (temp_r3_2 == 2) {
            SaveDataManager_StartDelete(gSaveDataManager);
            M2C_FIELD(arg0, s32 *, 0x2C) = 3;
        }
        break;
    case 3:
        SaveDataManager_Update(gSaveDataManager);
        temp_r3_3 = SaveDataManager_GetStatus(gSaveDataManager);
        M2C_FIELD(arg0, s32 *, 0x24) = temp_r3_3;
        if (temp_r3_3 == 2) {
            M2C_FIELD(arg0, s32 *, 0x1C) = 3;
            M2C_FIELD(arg0, s32 *, 0x2C) = 0;
            M2C_FIELD(arg0, s8 *, 0x19) = 0;
        } else if (temp_r3_3 > 2) {
            M2C_FIELD(arg0, s32 *, 0x2C) = 2;
            CSaveLoadTask_SetError(arg0, SaveDataManager_GetErrorKind(gSaveDataManager));
            M2C_FIELD(arg0, s8 *, 0x19) = 1;
        }
        break;
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x18) != 0) {
        CPadErrTask_SetWatch(gPadErrTask, M2C_FIELD(gGameData, s32 *, 0x7B38), 1);
    }
}

/* 8011A3FC size 0xF0 tested: mode 1: StartSave without the dialog steps | live: no code sets mode 1; mode +1c set to 1 by hand right after the ctor: it ran, called StartSave with the same 0x3200 bytes, ended with status 2 and "Da */
#define gSaveDataManager (*(void * *)&gSaveDataManager)
#define gGameData (*(u8 * *)&gGameData)
#define GameData_GetSlot ((s32 (*)(s32 arg0, s32 arg1))GameData_GetSlot)
#define SaveDataManager_GetErrorKind ((s32 (*)(void *arg0))SaveDataManager_GetErrorKind)
#define SaveDataManager_GetStatus ((s32 (*)(void *arg0))SaveDataManager_GetStatus)
#define SaveDataManager_StartSave ((void (*)(void *arg0, s32 arg1, s32 arg2))SaveDataManager_StartSave)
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
#undef gSaveDataManager
#undef gGameData
#undef GameData_GetSlot
#undef SaveDataManager_GetErrorKind
#undef SaveDataManager_GetStatus
#undef SaveDataManager_StartSave
