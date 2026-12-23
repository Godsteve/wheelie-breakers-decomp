/* game/menu/tune_dekki_edit_main__800D8BB8.c: CDekkiEditMain_Draw. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D8BB8 size 0x13C proven: vtable slot +10 of RTTI class CDekkiEditMain */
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
typedef struct DekkiEditMain {
    /* 0x000 */ u8 unk0[0x24];
    /* 0x024 */ CCardSet *cardSet;
    /* 0x028 */ EditView *view;
    /* 0x02C */ CScrollList *list;
    /* 0x030 */ u8 unk30[0xC0];
    /* 0x0F0 */ void *dialog;
    /* 0x0F4 */ u8 unkF4[0x14];
    /* 0x108 */ s32 state;
} DekkiEditMain;

extern void *g_sceneManager;
extern void *gCardInfoWindow;
void *SceneManager_GetLayer(void *self, s32 layer);
void CDekkiEditView_ClearSlots(EditView *self);
s32 CScrollList_NextVisible(CScrollList *self);
s32 CScrollList_GetCursorItem(CScrollList *self);
s32 CCardSet_GetStockCount(CCardSet *self, s32 cardId);
s32 CCardSet_GetDeckCount(CCardSet *self, s32 cardId);
void CDekkiEditView_SetSlotCard(EditView *self, u8 slot, s32 cardId, s32 deckCount, s32 stockCount);
void CDekkiEditView_SetCursor(EditView *self, u8 cursor, s32 cardId);
void CDekkiEditView_Draw(EditView *self);
void CCardInfoWindow_Draw(void *self);
void MenuDialogOk_Draw(void *self, void *layer, s32 drawGuide);

/* Draws the deck edit screen: the four visible cards with their numbers of copies, the Card Details page or the
 * message window, depending on the state. */
void CDekkiEditMain_Draw(DekkiEditMain *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);

    switch (self->state) {
    case 0: {
        s32 stockCount;
        s32 slot;
        s32 cardId;
        s16 cursor;
        CScrollList *list;

        /* the rows are filled again in every frame */
        CDekkiEditView_ClearSlots(self->view);
        list = self->list;
        /* read the visible cards from the top row on */
        list->iter = list->top;
        list->unk4 = 0;
        slot = 0;
        while ((cardId = CScrollList_NextVisible(self->list)) != -1) {
            stockCount = CCardSet_GetStockCount(self->cardSet, cardId);
            CDekkiEditView_SetSlotCard(self->view, slot, cardId, CCardSet_GetDeckCount(self->cardSet, cardId), stockCount);
            slot++;
        }
        /* the small card box shows the card at the cursor */
        cursor = self->list->cursor;
        CDekkiEditView_SetCursor(self->view, cursor, CScrollList_GetCursorItem(self->list));
        CDekkiEditView_Draw(self->view);
        break;
    }
    case 1:
        CCardInfoWindow_Draw(gCardInfoWindow);
        break;
    case 2:
        MenuDialogOk_Draw(self->dialog, layer, 1);
        break;
    case 3:
        MenuDialogOk_Draw(self->dialog, layer, 1);
        break;
    }
}
