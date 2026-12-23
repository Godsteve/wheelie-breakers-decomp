/* game/menu/tune_dekki_edit_main_part2.c  0x800D8CF4-0x800D8D64. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800D8CF4 size 0x70 tested: 0x6c object of edit main +28 | live: once on opening the editor, right after new, on the object 91E5DBE0 that Create, Draw and dtor then get */
typedef struct EditView {
    /* 0x00 */ CCardListPanel *listPanel;
    /* 0x04 */ s32 slotCards[8];
    /* 0x24 */ u8 unk24[8];
    /* 0x2C */ struct EditDeckIcon *deckIcon;
    /* 0x30 */ CTextPaneSet *detailPanes;
    /* 0x34 */ CCardDetailPanel *detail;
    /* 0x38 */ u8 cursor;
    /* 0x39 */ u8 unk39[0x13];
    /* 0x4C */ Vec3f scale;
    /* 0x58 */ void *unk58;
    /* 0x5C */ void *unk5C;
    /* 0x60 */ CButtonGuide *buttonGuide;
    /* 0x64 */ void *unk64;
} EditView;

void *memset(void *dst, s32 value, u32 size);

/* Constructor of the view of the deck edit screen: clears all pointers. cursor 0xFF means that no card is
 * chosen. */
EditView *CDekkiEditView_ctor(EditView *self) {
    memset(&self->deckIcon, 0, 4);
    memset(self->slotCards, 0, sizeof(self->slotCards));
    self->detailPanes = NULL;
    self->unk64 = NULL;
    self->buttonGuide = NULL;
    self->unk5C = NULL;
    self->unk58 = NULL;
    self->detail = NULL;
    self->cursor = 0xFF;
    return self;
}
