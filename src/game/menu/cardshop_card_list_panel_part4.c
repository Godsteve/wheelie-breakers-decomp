/* game/menu/cardshop_card_list_panel_part4.c  0x800C9648-0x800C9668. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

u8 CCardListPanel_GetSlotLock(s32 arg0, u32 arg1);

/* 800C9648 size 0x20 tested: returns slot byte +2ac, blocks buying/toggle | live: returns the first flag of SetSlotCard (1 for 1,0,0); =1 empties the price and blocks card details */
u8 CCardListPanel_GetSlotLock(s32 arg0, u32 arg1) {
    if (arg1 >= 4U) {
        return 0U;
    }
    return M2C_FIELD((arg0 + (arg1 * 0x2C8)), u8 *, 0x2AC);
}
