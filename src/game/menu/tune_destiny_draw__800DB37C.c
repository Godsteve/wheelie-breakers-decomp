/* game/menu/tune_destiny_draw__800DB37C.c: CDestinyDraw_WaitLoad. Belongs to game/menu/tune_destiny_draw.c, kept apart because its declarations differ from its neighbours'. */
/* 800DB37C size 0x254 tested: polls, builds deck view from save deck | live: held at 0: the screen stays black; released: it appears with all cards */
#include "wb/menu.h"

typedef struct Deck {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 cards[25];
    /* 0x34 */ s16 count;
    /* 0x36 */ s16 destinyCard;
    /* 0x38 */ s16 unk38;
} Deck; /* size 0x3A */

typedef struct DeckRecipe {
    /* 0x00 */ char name[0x40];
    /* 0x40 */ Deck deck;
} DeckRecipe; /* size 0x7A */

typedef struct DestinyDrawView {
    /* 0x0000 */ u8 unk0[0x33C2];
    /* 0x33C2 */ s16 destinyCard;
} DestinyDrawView;

typedef struct DestinyDraw {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 waitType;
    /* 0x02 */ u8 nextState;
    /* 0x03 */ u8 waiting;
    /* 0x04 */ void *menuData;
    /* 0x08 */ void *deckView;
    /* 0x0C */ void *dialog;
    /* 0x10 */ s8 cursor;
    /* 0x11 */ s8 dialogCursor;
    /* 0x12 */ u8 unk12[2];
    /* 0x14 */ void *thumb;
    /* 0x18 */ void *thumbPos;
    /* 0x1C */ Deck *deck;
    /* 0x20 */ void *res;
    /* 0x24 */ const char *title;
    /* 0x28 */ const char *helpText;
} DestinyDraw;

extern void *gCardInfo;
extern void *gFontMgr;
extern void *gTextData;
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 group, s32 kind, s32 id);
u32 TextData_IsReady(void *self);
s32 CardInfo_Update(void *self);
void MenuData_Update(void *self);
u32 MenuData_IsReady(void *self);
void MenuData_SetTitle(void *self, const char *title);
void *MenuData_GetFile(void *self, s32 index);
u32 FontMgr_IsFontLoaded(void *self, s32 font);
extern void *gGameData;
extern const char lbl_80257C68[];
u8 *GameData_GetActiveSlot(void *self);
void *G3dResource_ctor(void *self, void *file);
void *CDeckView_ctor(void *self);
void CDeckView_Create(void *self);
void CDeckView_SetDeck(void *self, s16 *cards, s32 count, void *cardStock, s16 focusCard);
void *CYesNoWindow_ctor(void *self);
void CCardInfoWindow_CreateInstance(void);
void *Model_ctorResByName(void *self, void *res, const char *name);
s32 Model_FindNode(void *self, const char *name, void **node);
void *CTextPaneSet_ctor(void *self);
void CTextPaneSet_CreateFromNode(void *self, void **node);

/* Waits for the files and then builds the Destiny Draw setting screen: deck view with the player's deck, yes/no
 * window, Card Details page and the place for the card picture. Returns 1 when ready, 0 while loading. */
s32 CDestinyDraw_WaitLoad(DestinyDraw *self) {
    void *textData = gTextData;
    void *cardInfo = gCardInfo;
    void *fontMgr = gFontMgr;
    s32 ready;

    MenuData_Update(self->menuData);
    ready = 0;
    /* all files must be there */
    if (TextData_IsReady(textData) == 1 && CardInfo_Update(cardInfo) == 0 && MenuData_IsReady(self->menuData) == 1
        && FontMgr_IsFontLoaded(fontMgr, 1) == 1 && FontMgr_IsFontLoaded(fontMgr, 2) == 1) {
        ready = 1;
    }
    if (ready) {
        void *res;
        void *view;
        void *dialog;
        void *layout;
        void *thumbPos;
        void *node;

        res = operator_new(4, 1);
        if (res != NULL) {
            res = G3dResource_ctor(res, MenuData_GetFile(self->menuData, 0));
        }
        self->res = res;
        /* title and help line */
        self->title = TextData_GetText(gTextData, 0x11, 1, 0xBE0);
        self->helpText = TextData_GetText(gTextData, 0x11, 1, 0x1772);
        MenuData_SetTitle(self->menuData, self->title);
        view = operator_new(0x33F4, 1);
        if (view != NULL) {
            view = CDeckView_ctor(view);
        }
        self->deckView = view;
        CDeckView_Create(self->deckView);
        /* byte 0x33B8: show the card cursor and the small card box */
        *((u8 *)self->deckView + 0x33B8) = 1;
        /* yes/no window */
        dialog = operator_new(0xC0, 1);
        if (dialog != NULL) {
            dialog = CYesNoWindow_ctor(dialog);
        }
        self->dialog = dialog;
        CCardInfoWindow_CreateInstance();
        /* the layout model is only used to read the place of the card picture */
        layout = operator_new(0x34, 1);
        if (layout != NULL) {
            layout = Model_ctorResByName(layout, self->res, lbl_80257C68 + 0x13); /* "e9100" */
        }
        thumbPos = operator_new(0x14, 1);
        if (thumbPos != NULL) {
            thumbPos = CTextPaneSet_ctor(thumbPos);
        }
        self->thumbPos = thumbPos;
        node = NULL;
        Model_FindNode(layout, lbl_80257C68 + 0x19, &node); /* "Model4" */
        CTextPaneSet_CreateFromNode(self->thumbPos, &node);
        if (layout != NULL) {
            Model_dtor(layout, 1);
        }
        /* deck of the player in the save slot */
        self->deck = (Deck *)(GameData_GetActiveSlot(gGameData) + 0x364);
        CDeckView_SetDeck(self->deckView, self->deck->cards, self->deck->count, NULL, self->deck->destinyCard);
        /* byte 0x33C0: hide the third background part */
        *((u8 *)self->deckView + 0x33C0) = 0;
        CDestinyDraw_SetState(self, 2);
        return 1;
    }
    return 0;
}
