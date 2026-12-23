/* game/menu/save_wii_remote_save_part4.c  0x800E1490-0x800E14E8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 Anm_GetObj(s32);
M2C_UNK Anm_Restart(s32);
void CWiiRemoteSaveView_SetProgressVisible(void *arg0, u8 arg1);
M2C_UNK Model_SetAnim(s32, s32);

/* 800E1490 size 0x58 tested: flag +ae and anim restart | live: 0 hides the ring, 1 shows it at the same place */
void CWiiRemoteSaveView_SetProgressVisible(void *arg0, u8 arg1) {
    M2C_FIELD(arg0, u8 *, 0xAE) = arg1;
    if (arg1 == 1) {
        Anm_Restart(*M2C_FIELD(arg0, s32 **, 0x50));
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x48), Anm_GetObj(*M2C_FIELD(arg0, s32 **, 0x50)));
    }
}
