/* game/menu/cardshop_card_list_panel_part3.c  0x800C9594-0x800C95C4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardListPanel_ClearSlots(CCardListPanel *self);
void CCardListPanel_SetTabCount(CCardListPanel *self, u32 arg1, s32 arg2);

/* 800C9594 size 0x18 proven: clears visible byte of the 4 slots */
void CCardListPanel_ClearSlots(CCardListPanel *self) {
    self->slots[0x14] = 0;
    self->slots[0x2DC] = 0;
    self->slots[0x5A4] = 0;
    self->slots[0x86C] = 0;
}

/* 800C95AC size 0x18 tested: count array +d78 printed by Draw | live: off: tab shows (0) */
void CCardListPanel_SetTabCount(CCardListPanel *self, u32 arg1, s32 arg2) {
    if (arg1 < 4U) {
        M2C_FIELD(&self->unk0_[(arg1 * 4) & 0x3FC], s32 *, 0xD78) = arg2;
    }
}
