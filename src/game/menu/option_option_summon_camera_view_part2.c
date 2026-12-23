/* game/menu/option_option_summon_camera_view_part2.c  0x80123B38-0x80123C30. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 GameData_GetActiveSlot(void *arg0);
void OptionSummonCameraView_SetItemState(s32 arg0, s32 arg1, s32 arg2);
void OptionSummonCameraView_SyncFromSave(void *arg0);
void OptionSummonCameraView_WriteToSave(void *arg0);
extern void *gGameData;

/* 80123B38 size 0xA8 proven: choice from save +917 */
void OptionSummonCameraView_SyncFromSave(void *arg0) {
    if ((s32) M2C_FIELD(GameData_GetActiveSlot(gGameData), u8 *, 0x917) != 0) {
        M2C_FIELD(arg0, s32 *, 0xA8) = 0;
        OptionSummonCameraView_SetItemState((s32) arg0, 0, 2);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA4) != 1) {
            OptionSummonCameraView_SetItemState((s32) arg0, 1, 1);
        }
    } else {
        M2C_FIELD(arg0, s32 *, 0xA8) = 1;
        OptionSummonCameraView_SetItemState((s32) arg0, 1, 2);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA0) != 1) {
            OptionSummonCameraView_SetItemState((s32) arg0, 0, 1);
        }
    }
}

/* 80123BE0 size 0x50 proven: save +917 from choice */
void OptionSummonCameraView_WriteToSave(void *arg0) {
    s32 temp_r3;

    temp_r3 = GameData_GetActiveSlot(gGameData);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA8) == 0) {
        M2C_FIELD(temp_r3, s8 *, 0x917) = 1;
        return;
    }
    M2C_FIELD(temp_r3, s8 *, 0x917) = 0;
}
