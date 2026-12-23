/* game/menu/menu_card_set_part5.c  0x800D1720-0x800D179C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardSet_Restore(CCardSet *self);
void CCardSet_SetFilter(CCardSet *self, u8 arg1);
void memcpy(u32 arg0, u32 arg1, s32 arg2);

/* 800D1720 size 0x7C proven: copies backup lists back */
void CCardSet_Restore(CCardSet *self) {
    memcpy((u32) self->deckList, (u32) self->backupDeckList, 0x1000);
    memcpy((u32) self->stockList, (u32) self->backupStockList, 0x1F8);
    memcpy((u32) self->entries, (u32) self->backup, 0x5E8);
    self->deckCount = self->backupCounts[2];
    self->stockCount = self->backupCounts[0];
    M2C_FIELD(self, s32 *, 0xBDC) = (s32) self->backupCounts[1];
    CCardSet_SetFilter(self, self->filter);
}
