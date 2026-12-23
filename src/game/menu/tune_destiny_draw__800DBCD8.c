/* game/menu/tune_destiny_draw__800DBCD8.c: CDestinyDraw_SetState. Belongs to game/menu/tune_destiny_draw.c, kept apart because its declarations differ from its neighbours'. */
/* 800DBCD8 size 0x184 proven: state byte and title/help/dialog */
#include "wb/menu.h"

s32 CardInfo_GetCardDetailName(void *arg0, s32 arg1);
s32 TextData_GetText(void *arg0, s32 arg1, s32 arg2, s32 arg3);
typedef struct DestinyDrawDeck {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 cards[26];
    /* 0x36 */ s16 destinyCard;
} DestinyDrawDeck;

typedef struct DestinyDrawView {
    /* 0x0000 */ u8 unk0[0x33C2];
    /* 0x33C2 */ s16 destinyCard;
} DestinyDrawView;

typedef struct DestinyDraw {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ void *menuData;
    /* 0x08 */ DestinyDrawView *deckView;
    /* 0x0C */ void *dialog;
    /* 0x10 */ s8 cursor;
    /* 0x11 */ u8 dialogCursor;
    /* 0x12 */ u8 unk12[0xA];
    /* 0x1C */ DestinyDrawDeck *deck;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ const char *title;
} DestinyDraw;

typedef struct GameDataDirty {
    /* 0x0000 */ u8 unk0[0x7B35];
    /* 0x7B35 */ u8 modified;
} GameDataDirty;

extern void *gCardInfo;
extern GameDataDirty *gGameData;
extern void *gTextData;
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpVisible(void *self, s32 visible);

/* Changes the state of the Destiny Draw setting screen and prepares it: 2 choose a card, 3 Card Details page, 4
 * yes/no question, 5 store the card, 6 leave. */
void CDestinyDraw_SetState(DestinyDraw *self, u8 state) {
    self->state = state;
    self->unk1 = 0;
    self->unk3 = 0;
    switch (self->state) {
    case 2:
        MenuData_SetTitle(self->menuData, self->title);
        MenuData_SetHelpVisible(self->menuData, 1);
        /* window type 0 = Yes and No */
        CYesNoWindow_SetType(self->dialog, 0);
        self->dialogCursor = 0;
        CYesNoWindow_ResetCursor(self->dialog, 0);
        break;
    case 3:
        MenuData_SetHelpVisible(self->menuData, 0);
        break;
    case 4:
        /* the question shows the name of the card */
        CYesNoWindow_SetMessage(self->dialog, CardInfo_GetCardDetailName(gCardInfo, self->deck->cards[self->cursor]), 0, 0);
        CYesNoWindow_SetCaption(self->dialog, TextData_GetText(gTextData, 0x11, 0, 0xBD5), 0, 0);
        break;
    case 5:
        /* store the card in the save slot and mark it in the deck view */
        self->deck->destinyCard = self->deck->cards[self->cursor];
        self->deckView->destinyCard = self->deck->destinyCard;
        /* window type 1 = only OK */
        CYesNoWindow_SetType(self->dialog, 1);
        gGameData->modified = 1;
        CYesNoWindow_SetCaption(self->dialog, TextData_GetText(gTextData, 0x11, 0, 0xBC9), 0, 0);
        break;
    case 6:
        break;
    }
}
