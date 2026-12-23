/* game/menu/cardshop_card_list_panel_part2.c  0x800C929C-0x800C9320. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK Anm_SetFrame(s32, f32);
void CCardListPanel_SetTab(void *arg0, u8 arg1);

/* 800C929C size 0x84 tested: sets both tab anims to frame a1 and +20 | live: off: old tab stays in front while the list changes */
void CCardListPanel_SetTab(void *arg0, u8 arg1) {
    if (arg1 < 4U) {
        Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0x18), (f32) arg1);
        Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0x1C), (f32) arg1);
        M2C_FIELD(arg0, u8 *, 0x20) = arg1;
    }
}
