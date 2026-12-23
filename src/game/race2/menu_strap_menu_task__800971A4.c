/* game/race2/menu_strap_menu_task__800971A4.c: StrapMenu_CheckNandSpace. Belongs to game/race2/menu_strap_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800971A4 size 0x184 proven: save space 0x3200 test and messages */
#include "wb/race2.h"

extern void *gSaveDataManager;
extern void *gTextData;
typedef struct CPadErrTask {
    u8 unk0[0x18];
    void *errorWindow; /* 0x18 */
} CPadErrTask;
extern CPadErrTask *gPadErrTask;

typedef struct StrapMenuNand {
    u8 unk0[0xC];
    s32 nandState; /* 0xC: 2 banner check, 3 error window */
    u8 unk10[0x29];
    char message[0x100]; /* 0x39 */
} StrapMenuNand;

#pragma cplusplus on
extern "C" {
void SaveDataManager_Create(void *self);
void SaveDataManager_Init(void *self);
s32 SaveDataManager_Exists(void *self);
void SaveDataManager_StartBannerCheck(void *self);
s32 SaveDataManager_CheckFreeSpace(void *self, u32 size);
s32 SaveDataManager_GetErrorKind(void *self);
s32 SaveDataManager_CalcBlocks(void *self, u32 size);
char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void CErrorWindow_SetButtonCount(void *self, s32 count);
void CErrorWindow_SetButtonText(void *self, s32 button, char *text);
void CErrorWindow_SetMessage(void *self, char *text);
s32 sprintf(char *dst, const char *format, ...);
char *strcpy(char *dst, const char *src);

/* Returns 0 when there is no save file but room for one; otherwise 1, with nandState set. */
s32 StrapMenu_CheckNandSpace(StrapMenuNand *self) {
    void *window;
    void *saveData = gSaveDataManager;

    if (saveData == NULL) {
        SaveDataManager_Create(saveData);
        SaveDataManager_Init(gSaveDataManager);
        saveData = gSaveDataManager;
    }

    if (SaveDataManager_Exists(saveData)) {
        self->nandState = 2;
        SaveDataManager_StartBannerCheck(gSaveDataManager);
        return 1;
    }
    if (SaveDataManager_CheckFreeSpace(saveData, 0x3200)) {
        return 0;
    }
    window = gPadErrTask->errorWindow;
    CErrorWindow_SetButtonCount(window, 2);
    CErrorWindow_SetButtonText(window, 0, TextData_GetText(gTextData, 31, 1, 5020));
    CErrorWindow_SetButtonText(window, 1, TextData_GetText(gTextData, 31, 2, 5020));
    if (SaveDataManager_GetErrorKind(saveData) == 7) {
        char *format = TextData_GetText(gTextData, 31, 0, 5020);
        sprintf(self->message, format, SaveDataManager_CalcBlocks(saveData, 0x3200));
    } else {
        strcpy(self->message, TextData_GetText(gTextData, 31, 0, 5021));
    }
    CErrorWindow_SetMessage(window, self->message);
    self->nandState = 3;
    return 1;
}
}
#pragma cplusplus reset
