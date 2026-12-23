/* game/menu/cardshop_card_list_panel__800C9500.c: CCardListPanel_SetCursor. Belongs to game/menu/cardshop_card_list_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 800C9500 size 0x94 tested: cursor visible/hidden by card id and moves it to slot | live: off: frame stays while the selection moves */
#include "wb/menu.h"

typedef struct CardListPanel {
    /* 0x000 */ u8 unk0[0x1D8];
    /* 0x1D8 */ Vec3f cursorPos;
    /* 0x1E4 */ u8 cursorVisible;
    /* 0x1E5 */ u8 unk1E5[0xB];
    /* 0x1F0 */ struct {
        /* 0x00 */ u8 unk0[8];
        /* 0x08 */ Vec3f pos;
        /* 0x14 */ u8 unk14[0x2B4];
    } slots[4];
} CardListPanel;

void *memcpy(void *dst, const void *src, u32 size);

/* Puts the cursor of the card list on a slot. Returns 0 and hides the cursor when cardId is no valid card (-1,
 * or 126 and above), else 1. */
s32 CCardListPanel_SetCursor(CardListPanel *self, u8 slot, s32 cardId) {
    Vec3f pos;

    if (cardId >= 126 || cardId == -1) {
        self->cursorVisible = 0;
        return 0;
    }
    self->cursorVisible = 1;
    if (slot < 4) {
        memcpy(&pos, &self->slots[slot].pos, sizeof(Vec3f));
        pos.y += 0.1f;
        memcpy(&self->cursorPos, &pos, sizeof(Vec3f));
    }
    return 1;
}
