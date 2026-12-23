/* game/menu/menu_yes_no_window_part3.c  0x800E80F8-0x800E8188. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 Anm_GetObj(s32);
s32 Anm_IsEnd(void *arg0);
M2C_UNK Anm_Restart(s32);
s32 CYesNoWindow_IsDecideEnd(void *arg0);
void CYesNoWindow_PlayDecide(void *arg0);
M2C_UNK Model_SetAnim(s32, s32);

/* 800E80F8 size 0x78 proven: decide anims of current button */
void CYesNoWindow_PlayDecide(void *arg0) {
    void *temp_r31;

    temp_r31 = arg0 + (M2C_FIELD(arg0, u8 *, 0xA7) * 0x10);
    Anm_Restart(M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x20), s32 *, 8));
    Model_SetAnim(M2C_FIELD(temp_r31, s32 *, 0x18), Anm_GetObj(M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x20), s32 *, 8)));
    Anm_Restart(M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x20), s32 *, 0x14));
    Model_SetAnim(M2C_FIELD(temp_r31, s32 *, 0x18), Anm_GetObj(M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x20), s32 *, 0x14)));
}

/* 800E8170 size 0x18 proven: steps decide anim */
s32 CYesNoWindow_IsDecideEnd(void *arg0) {
    return Anm_IsEnd(M2C_FIELD(M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0xA7) * 0x10)), void **, 0x20), void **, 0x14));
}
