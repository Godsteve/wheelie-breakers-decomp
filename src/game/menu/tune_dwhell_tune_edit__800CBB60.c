/* game/menu/tune_dwhell_tune_edit__800CBB60.c: CDwhellTuneEditMain_Release. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CBB60 size 0x158 proven: vtable slot +14 of RTTI class CDwhellTuneEditMain */
#include "wb/menu.h"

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

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void __destroy_new_array(void *array, void *(*dtor)(CTextPaneSet *, s32));
void *memset(void *dst, s32 value, u32 size);
void CDwhellTuneView_dtor(void *self, s32 flag);
void CardListView_dtor(void *self, s32 flag);
void *CButtonGuide_dtor(CButtonGuide *self, s32 flag);
void CCardSet_dtor(CCardSet *self, s32 flag);

/* Frees everything the screen for Duel Runner parts owns and sets its fields back to empty, so that it can be
 * built again. */
void CDwhellTuneEditMain_Release(TuneEditMain *self) {
    if (self->view != NULL) {
        CDwhellTuneView_dtor(self->view, 1);
        self->view = NULL;
    }
    if (self->scrollList != NULL) {
        CScrollList_dtor(self->scrollList, 1);
        self->scrollList = NULL;
    }
    if (self->cardListView != NULL) {
        CardListView_dtor(self->cardListView, 1);
        self->cardListView = NULL;
    }
    if (self->panes != NULL) {
        CTextPaneSet_dtor(self->panes, 1);
        self->panes = NULL;
    }
    if (self->detail != NULL) {
        CCardDetailPanel_dtor(self->detail, 1);
        self->detail = NULL;
    }
    if (self->cardPanes != NULL) {
        __destroy_new_array(self->cardPanes, CTextPaneSet_dtor);
        self->cardPanes = NULL;
    }
    if (self->buttonGuide != NULL) {
        CButtonGuide_dtor(self->buttonGuide, 1);
        self->buttonGuide = NULL;
    }
    if (self->cardSet != NULL) {
        CCardSet_dtor(self->cardSet, 1);
        self->cardSet = NULL;
    }
    /* The card window exists only once in the game; it is freed as well. */
    CCardInfoWindow_DeleteInstance();
    /* Same values as in the constructor. */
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
}
