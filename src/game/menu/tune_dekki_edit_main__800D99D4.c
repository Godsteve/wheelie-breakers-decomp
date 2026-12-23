/* game/menu/tune_dekki_edit_main__800D99D4.c: CDekkiEditView_SetCursor. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D99D4 size 0x54 proven: forwards to panel, stores card for detail */
#include "wb/menu.h"

typedef struct EditView {
    /* 0x00 */ CCardListPanel *listPanel;
    /* 0x04 */ s32 slotCards[8];
    /* 0x24 */ u8 unk24[8];
    /* 0x2C */ struct EditDeckIcon *deckIcon;
    /* 0x30 */ CTextPaneSet *detailPanes;
    /* 0x34 */ CCardDetailPanel *detail;
    /* 0x38 */ u8 cardId; /* card under the cursor, 0xFF none */
    /* 0x39 */ u8 unk39[0x13];
    /* 0x4C */ Vec3f scale;
    /* 0x58 */ void *unk58;
    /* 0x5C */ void *unk5C;
    /* 0x60 */ CButtonGuide *buttonGuide;
    /* 0x64 */ void *unk64;
} EditView;

s32 CCardListPanel_SetCursor(CCardListPanel *self, u8 row, s32 slot);

/* Puts the cursor on a row of the card list and remembers the card for the small card box; 0xFF if the list did
 * not accept it. */
void CDekkiEditView_SetCursor(EditView *self, u8 slot, s32 cardId) {
    if (CCardListPanel_SetCursor(self->listPanel, slot, cardId) != 0) {
        self->cardId = cardId;
    } else {
        self->cardId = 0xFF;
    }
}
