/* game/menu/cardshop_card_shop__800C9BAC.c: CCardShop_Release. Belongs to game/menu/cardshop_card_shop.c, kept apart because its declarations differ from its neighbours'. */
/* 800C9BAC size 0x158 proven: deletes every member object */
#include "wb/menu.h"

extern void *CTextPaneSet_dtor(void *, s32);
void __destroy_new_array(void *array, void *dtor);
void operator_delete_array(void *ptr);
void __dl__FPv(void *ptr);
void CardListView_dtor(void *self, s32 flag);
void CCardSet_dtor(void *self, s32 flag);
void CCardShopList_dtor(void *self, s32 flag);
void CYesNoWindow_dtor(void *self, s32 flag);
void CCardDetailPanel_dtor(void *self, s32 flag);
void CScrollList_dtor(void *self, s32 flag);
void *CButtonGuide_dtor(void *self, s32 flag);
void Model_dtor(void *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void CCardInfoWindow_DeleteInstance(void);
typedef struct Shop {
    u8 state;                   /* 0x00 */
    u8 unk1[3];
    void *cardSet;              /* 0x04 */
    void *menuData;             /* 0x08 */
    void *listView;             /* 0x0C */
    void *dialog;               /* 0x10 yes / no window */
    void *cards;                /* 0x14 CCardShopList */
    void *scrollList;           /* 0x18 */
    u8 unk1C[4];
    void *model;                /* 0x20 */
    u8 unk24[4];
    void *panes;                /* 0x28 */
    void *detailPanel;          /* 0x2C */
    u8 unk30[0x18];
    void *buttonGuide;          /* 0x48 */
    u8 unk4C[0xC];
    void *res;                  /* 0x58 */
} Shop;

/* Frees everything the shop owns: list, card set, dialog, detail panel, button guide, model, text places and
 * layout file. */
void CCardShop_Release(Shop *self) {
    if (self->listView != NULL) {
        CardListView_dtor(self->listView, 1);
        self->listView = NULL;
    }
    if (self->cardSet != NULL) {
        CCardSet_dtor(self->cardSet, 1);
        self->cardSet = NULL;
    }
    if (self->cards != NULL) {
        CCardShopList_dtor(self->cards, 1);
        self->cards = NULL;
    }
    if (self->dialog != NULL) {
        CYesNoWindow_dtor(self->dialog, 1);
        self->dialog = NULL;
    }
    if (self->detailPanel != NULL) {
        CCardDetailPanel_dtor(self->detailPanel, 1);
        self->detailPanel = NULL;
    }
    if (self->scrollList != NULL) {
        CScrollList_dtor(self->scrollList, 1);
        self->scrollList = NULL;
    }
    if (self->buttonGuide != NULL) {
        CButtonGuide_dtor(self->buttonGuide, 1);
        self->buttonGuide = NULL;
    }
    /* The menu files are shared with other screens, so they are not freed here. */
    self->menuData = NULL;
    /* The card window exists only once in the game; it is freed as well. */
    CCardInfoWindow_DeleteInstance();
    if (self->model != NULL) {
        Model_dtor(self->model, 1);
        self->model = NULL;
    }
    if (self->panes != NULL) {
        __destroy_new_array(self->panes, CTextPaneSet_dtor);
        self->panes = NULL;
    }
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
}
