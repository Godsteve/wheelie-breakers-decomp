/* game/menu/tune_dekki_edit_main__800D963C.c: CDekkiEditView_DrawDeckCount. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D963C size 0x1B0 proven: "name(n)" coloured red/blue by limits 15 and 25 */
#include "wb/menu.h"

typedef struct EditDeckIcon {
    /* 0x00 */ void *model;
    /* 0x04 */ u8 unk4[0xC];
    /* 0x10 */ Vec3f *pos;
    /* 0x14 */ u8 visible;
} EditDeckIcon;

typedef struct EditView {
    /* 0x00 */ CCardListPanel *listPanel;
    /* 0x04 */ s32 slotCards[6];
    /* 0x1C */ void *anims[2];
    /* 0x24 */ s32 deckCount;
    /* 0x28 */ s32 stockCount;
    /* 0x2C */ EditDeckIcon *deckIcon;
    /* 0x30 */ CTextPaneSet *detailPanes;
    /* 0x34 */ CCardDetailPanel *detail;
    /* 0x38 */ u8 cursor;
    /* 0x39 */ u8 unk39[0xB];
    /* 0x44 */ const char *deckCountFormat;
    /* 0x48 */ const char *stockCountFormat;
    /* 0x4C */ Vec3f scale;
    /* 0x58 */ CButtonGuide *unk58;
    /* 0x5C */ CButtonGuide *unk5C;
    /* 0x60 */ CButtonGuide *buttonGuide;
    /* 0x64 */ void *res;
    /* 0x68 */ u8 showStock;
} EditView;
extern const char lbl_80257BE0[];
void *memset(void *dst, s32 value, u32 size);
s32 sprintf(char *dst, const char *format, ...);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);

/* Draws the number of cards in the deck and in the trunk. The number of the open list is drawn fully visible,
 * the other one half transparent. */
void CDekkiEditView_DrawDeckCount(EditView *self) {
    CTextPaneSet *panes = self->detailPanes;
    CTextPane *pane;
    char text[0x40];

    memset(text, 0, sizeof(text));
    pane = CTextPaneSet_GetPane(panes, 0);
    if (pane != NULL && self->deckCountFormat != NULL) {
        if (!self->showStock) {
            /* a deck needs 15 to 25 cards; other numbers use their own format strings (probably another colour) */
            if (self->deckCount < 15) {
                sprintf(text, lbl_80257BE0 + 0x1F, self->deckCountFormat, self->deckCount);
            } else if (self->deckCount > 25) {
                sprintf(text, lbl_80257BE0 + 0x35, self->deckCountFormat, self->deckCount);
            } else {
                sprintf(text, lbl_80257BE0 + 0x4A, self->deckCountFormat, self->deckCount);
            }
            CTextPane_DrawText(pane, text, 0, -1);
        } else {
            sprintf(text, lbl_80257BE0 + 0x4A, self->deckCountFormat, self->deckCount);
            /* colour FFFFFFB4: white, partly transparent */
            CTextPane_DrawText(pane, text, 0, -0x4C);
        }
    }
    memset(text, 0, sizeof(text));
    /* the same for the trunk */
    pane = CTextPaneSet_GetPane(panes, 1);
    if (pane != NULL && self->stockCountFormat != NULL) {
        sprintf(text, lbl_80257BE0 + 0x4A, self->stockCountFormat, self->stockCount);
        if (self->showStock == 1) {
            CTextPane_DrawText(pane, text, 0, -1);
        } else {
            CTextPane_DrawText(pane, text, 0, -0x4C);
        }
    }
}
