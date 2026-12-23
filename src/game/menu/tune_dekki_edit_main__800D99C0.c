/* game/menu/tune_dekki_edit_main__800D99C0.c: CDekkiEditView_SetSlotCard. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D99C0 size 0x14 proven: forwards to CCardListPanel_SetSlotCard */
#include "wb/menu.h"

typedef struct EditView {
    /* 0x00 */ CCardListPanel *listPanel;
} EditView;

void CCardListPanel_SetSlotCard(CCardListPanel *self, u8 slot, s32 cardId, s32 deckCount, s32 stockCount, s32 locked, s32 flag2, s32 soldOut);

/* Sets the card and its numbers of copies in deck and trunk for one row of the list. The other flags of the row
 * stay off. */
void CDekkiEditView_SetSlotCard(EditView *self, u8 slot, s32 cardId, s32 deckCount, s32 stockCount) {
    CCardListPanel_SetSlotCard(self->listPanel, slot, cardId, deckCount, stockCount, 0, 0, 0);
}
