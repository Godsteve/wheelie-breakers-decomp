/* game/menu/cardshop_card_list_panel__800C9498.c: CCardListPanel_SetCursorSlot. Belongs to game/menu/cardshop_card_list_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 800C9498 size 0x68 tested: copies slot position to cursor part +1d8 | live: called 2 and 3: frame on row 2 and 3 */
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

/* Puts the cursor of the card list on one of the four slots, slightly in front of it. It does not change
 * whether the cursor is visible. */
void CCardListPanel_SetCursorSlot(CardListPanel *self, u32 slot) {
    Vec3f pos;

    if (slot < 4) {
        memcpy(&pos, &self->slots[slot].pos, sizeof(Vec3f));
        pos.y += 0.1f;
        memcpy(&self->cursorPos, &pos, sizeof(Vec3f));
    }
}
