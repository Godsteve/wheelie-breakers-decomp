/* game/race2/menu_strap_menu_task_part2.c  0x80096CD8-0x80096E38. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

M2C_UNK CErrorWindow_Draw(s32);
s32 CErrorWindow_Exec(s32, M2C_UNK);
s32 SaveDataManager_GetStatus(s32);
M2C_UNK SaveDataManager_Update(s32);
s32 SceneManager_GetLayer(s32, M2C_UNK);
M2C_UNK StrapDisp_Draw(s32, s32);
u32 StrapMenu_CheckNandSpace();
void StrapMenu_Draw(void *arg0);
u32 StrapMenu_Update(void *arg0);
s32 StrapMenu_UpdateStrap();
M2C_UNK System_RequestExit(s32, M2C_UNK);
extern void *gGameData;
extern void *gPadErrTask;
extern s32 gSaveDataManager;
extern void *g_homeButton;
extern s32 g_sceneManager;
extern s32 g_system;

/* 80096CD8 size 0xF8 proven: strap then NAND check states */
u32 StrapMenu_Update(void *arg0) {
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r3_2;
    u32 var_r31;

    var_r31 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
    switch (temp_r0) {                              /* irregular */
    case 0:
        if (StrapMenu_UpdateStrap() == 0) {
            M2C_FIELD(g_homeButton, s8 *, 0x64) = 1;
            M2C_FIELD(arg0, s32 *, 0xC) = 1;
        }
        break;
    case 1:
        var_r31 = StrapMenu_CheckNandSpace();
        break;
    case 2:
        SaveDataManager_Update(gSaveDataManager);
        temp_r3 = SaveDataManager_GetStatus(gSaveDataManager);
        var_r31 = (u32) ((2 - temp_r3) | (temp_r3 - 2)) >> 0x1FU;
        break;
    case 3:
        var_r31 = 1;
        temp_r3_2 = CErrorWindow_Exec(M2C_FIELD(gPadErrTask, s32 *, 0x18), 0);
        if (temp_r3_2 == 1) {
            var_r31 = 0;
            M2C_FIELD(gGameData, s8 *, 0x7B34) = 1;
        } else if (temp_r3_2 == 2) {
            System_RequestExit(g_system, 3);
        }
        break;
    }
    return var_r31;
}

/* 80096DD0 size 0x68 proven: forwards draw */
void StrapMenu_Draw(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0xC) == 3) {
        CErrorWindow_Draw(M2C_FIELD(gPadErrTask, s32 *, 0x18));
        return;
    }
    StrapDisp_Draw(M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x18) * 4)), s32 *, 4), SceneManager_GetLayer(g_sceneManager, 1));
}
