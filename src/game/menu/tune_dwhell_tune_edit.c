/* game/menu/tune_dwhell_tune_edit.c  0x800CBAE0-0x800CBB60. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800CBAE0 size 0x80 proven: writes RTTI vtable lbl_8026F158 */
typedef struct TuneEditMain {
    /* 0x00 */ void **vtable;
    /* 0x04 */ CTextPaneSet *cardPanes;
    /* 0x08 */ void *view;
    /* 0x0C */ void *cardListView;
    /* 0x10 */ CCardDetailPanel *detail;
    /* 0x14 */ u8 state;
    /* 0x15 */ u8 done;
    /* 0x16 */ u8 next;
    /* 0x17 */ u8 busy;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ CCardSet *cardSet;
    /* 0x20 */ CScrollList *scrollList;
    /* 0x24 */ u8 unk24;
    /* 0x28 */ CTextPaneSet *panes;
    /* 0x2C */ s32 slotCards[6];
    /* 0x44 */ s32 unk44;
    /* 0x48 */ u8 unk48[0x10];
    /* 0x58 */ CButtonGuide *buttonGuide;
    /* 0x5C */ u8 unk5C;
} TuneEditMain;

extern void *__vt__CDwhellTuneEditMain[];
void *CTuneProcBase_ctor(TuneEditMain *self);
void *memset(void *dst, s32 value, u32 size);

/* Constructor of the screen for putting cards on a Duel Runner. All parts of the screen are created later. */
TuneEditMain *CDwhellTuneEditMain_ctor(TuneEditMain *self) {
    CTuneProcBase_ctor(self);
    self->vtable = __vt__CDwhellTuneEditMain;
    self->next = 0;
    self->cardListView = NULL;
    self->view = NULL;
    self->cardSet = NULL;
    self->unk24 = 0;
    self->detail = NULL;
    self->cardPanes = NULL;
    self->buttonGuide = NULL;
    self->unk44 = 0;
    memset(self->slotCards, 0, sizeof(self->slotCards));
    self->unk5C = 0;
    return self;
}
