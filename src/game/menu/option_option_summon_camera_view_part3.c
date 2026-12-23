/* game/menu/option_option_summon_camera_view_part3.c  0x80123C70-0x80123C98. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK MenuData_SetHelpText(s32, s32, void *);
void OptionSummonCameraView_SetGuideVisible(void *arg0, s8 arg1);
void OptionSummonCameraView_UpdateHelp(void *arg0);
extern s32 gMenuData;

/* 80123C70 size 0x8 tested: renamed after live tests of the functions around it */
void OptionSummonCameraView_SetGuideVisible(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x164) = arg1;
}

/* 80123C78 size 0x20 proven: Menu_SetHelp with text of choice */
void OptionSummonCameraView_UpdateHelp(void *arg0) {
    MenuData_SetHelpText(gMenuData, M2C_FIELD((arg0 + ((M2C_FIELD(arg0, s32 *, 0xA8) + 3) * 4)), s32 *, 0x150), arg0);
}
