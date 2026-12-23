/* game/menu/tune_dwhell_tune_edit__800CD5F8.c: CDwhellTuneEditMain_Draw. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CD5F8 size 0xEC proven: vtable slot +10 of RTTI class CDwhellTuneEditMain */
#include "wb/menu.h"

typedef struct TuneViewModel {
    /* 0x0 */ void *model;
    /* 0x4 */ CTextPaneSet *pane;   /* position in the layout */
    /* 0x8 */ u8 visible;
} TuneViewModel; /* size 0xC */

typedef struct TuneViewPart {
    /* 0x00 */ void *model;
    /* 0x04 */ CTextPaneSet *pane;
    /* 0x08 */ u8 visible;
    /* 0x0C */ void **anims;
    /* 0x10 */ s32 animCount;
} TuneViewPart; /* size 0x14 */

typedef struct TuneView {
    /* 0x000 */ void *res;
    /* 0x004 */ CTextPaneSet *panes;
    /* 0x008 */ TuneViewModel models[4];
    /* 0x038 */ TuneViewModel slotModels[5];
    /* 0x074 */ TuneViewPart gauges[3];
    /* 0x0B0 */ TuneViewPart setEffect;
    /* 0x0C4 */ TuneViewPart unkC4;
    /* 0x0D8 */ TuneViewPart cursor;
    /* 0x0EC */ CCardThumb *thumbs[5];
    /* 0x100 */ CCardThumb *setThumb;       /* card that is being put in */
    /* 0x104 */ s32 cards[5];
    /* 0x118 */ char bikeName[0x80];
    /* 0x198 */ const char *texts[3];
    /* 0x1A4 */ u8 unk1A4[0x10];
    /* 0x1B4 */ void *preview;              /* CRidePreview */
    /* 0x1B8 */ u8 unk1B8[0x48];
    /* 0x200 */ const char *firstName;
    /* 0x204 */ u8 cursorSlot;
    /* 0x205 */ u8 unk205;
    /* 0x206 */ s16 bike;
    /* 0x208 */ s16 colour;
    /* 0x20A */ u8 unk20A;
    /* 0x20B */ u8 unk20B;
    /* 0x20C */ s32 unk20C;
    /* 0x210 */ u8 isNew[1];
} TuneView;
typedef struct TuneEditMain {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ void *cardPanes;
    /* 0x08 */ TuneView *view;
    /* 0x0C */ void *listPanel;
    /* 0x10 */ void *detail;
    /* 0x14 */ u8 state;            /* 0 and 3 bike, 1 card list, 2 card window */
    /* 0x15 */ u8 unk15;
    /* 0x16 */ s8 slot;
    /* 0x17 */ u8 unk17[9];
    /* 0x20 */ void *scrollList;
    /* 0x24 */ u8 unk24[0x34];
    /* 0x58 */ void *buttonGuide;
} TuneEditMain;
extern void *gCardInfo;
extern void *gCardInfoWindow;
const char *CardInfo_GetCardDetailName(void *self, s32 cardId);
void CDwhellTuneView_Draw(TuneView *self);
void CDwhellTuneView_DrawCardName(TuneView *self, const char *name);
void CCardListPanel_Draw(void *self);
void CButtonGuide_Draw(void *self);
s32 CScrollList_GetCursorItem(void *self);
void CCardDetailPanel_DrawCard(void *self, u8 slot, void *panes, s32 showNew);
void CCardDetailPanel_DrawFrame(void *self);
void CCardInfoWindow_Draw(void *self);

/* Draws the Duel Runner tuning screen: the runner with its slots, the card list with the details of the card at
 * the cursor, or the card window, depending on the state. */
void CDwhellTuneEditMain_Draw(TuneEditMain *self) {
    const char *name = CardInfo_GetCardDetailName(gCardInfo, self->view->cards[self->slot]);

    switch (self->state) {
    /* States 0 and 3: slots, and the name of the card in the slot at the cursor. */
    case 0:
    case 3:
        CDwhellTuneView_Draw(self->view);
        CDwhellTuneView_DrawCardName(self->view, name);
        break;
    case 1:
        CCardListPanel_Draw(self->listPanel);
        CButtonGuide_Draw(self->buttonGuide);
        /* FF means that the list has no card at the cursor; then only the empty frame is drawn. */
        if ((u8)CScrollList_GetCursorItem(self->scrollList) != 0xFF) {
            CCardDetailPanel_DrawCard(self->detail, CScrollList_GetCursorItem(self->scrollList), self->cardPanes, 0);
        } else {
            CCardDetailPanel_DrawFrame(self->detail);
        }
        break;
    case 2:
        CCardInfoWindow_Draw(gCardInfoWindow);
        break;
    }
}
