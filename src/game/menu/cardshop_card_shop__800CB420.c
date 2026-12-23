/* game/menu/cardshop_card_shop__800CB420.c: CCardShop_SetState. Belongs to game/menu/cardshop_card_shop.c, kept apart because its declarations differ from its neighbours'. */
/* 800CB420 size 0x158 proven: writes state +0 and sets title/help/dialog texts */
#include "wb/menu.h"

typedef struct GameData {
    u8 unk0[0x7B35];
    u8 modified;                /* 0x7B35 */
    u8 player;                  /* 0x7B36 */
    s32 pad;                    /* 0x7B38 */
} GameData;
extern GameData *gGameData;
extern void *g_padManager;
extern void *gMenuData;
typedef struct Shop {
    u8 state;                   /* 0x00 */
    u8 unk1;
    u8 unk2;
    u8 unk3;
    void *cardSet;              /* 0x04 */
    void *menuData;             /* 0x08 */
    void *listView;             /* 0x0C */
    void *dialog;               /* 0x10 yes / no window */
    void *cards;                /* 0x14 */
    void *scrollList;           /* 0x18 */
    u8 unk1C;
    u8 unk1D;
    u8 unk1E[0x1E];
    const char *title;          /* 0x3C */
    const char *helpText;       /* 0x40 */
    const char *helpTextClassic; /* 0x44 used with the Classic Controller */
    u8 unk48[0x14];
    s32 hasClassic;             /* 0x5C */
} Shop;
s32 Pad_HasClassic(void *self, s32 pad);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpText(void *self, const char *text);
void MenuData_SetHelpVisible(void *self, s32 visible);
void CYesNoWindow_ResetCursor(void *self, u8 cursor);
void CYesNoWindow_SetType(void *self, s32 type);
s32 CScrollList_GetCursorItem(void *self);
void CCardShop_SetDialogText(Shop *self, s32 item, s32 kind);
void CCardShop_StoreToSave(Shop *self);

/* Changes the state of the shop and prepares the screen for it: 2 list, 3 card window, 4 question before
 * buying, 5 message after buying, 6 not enough money. */
void CCardShop_SetState(Shop *self, s32 state) {
    self->unk1 = 0;
    self->unk3 = 0;
    switch (state) {
    /* Title and help line, which depends on the controller in use; the dialog starts at its first button again. */
    case 2:
        MenuData_SetTitle(self->menuData, self->title);
        MenuData_SetHelpVisible(self->menuData, 1);
        self->hasClassic = Pad_HasClassic(g_padManager, gGameData->pad);
        if (self->hasClassic) {
            MenuData_SetHelpText(self->menuData, self->helpTextClassic);
        } else {
            MenuData_SetHelpText(self->menuData, self->helpText);
        }
        self->unk1D = 0;
        CYesNoWindow_ResetCursor(self->dialog, 0);
        break;
    /* The card window covers the help line. */
    case 3:
        MenuData_SetHelpVisible(self->menuData, 0);
        break;
    /* Type 0 is the dialog with yes and no, type 1 the one with a single button. */
    case 4:
        CCardShop_SetDialogText(self, CScrollList_GetCursorItem(self->scrollList), 2);
        CYesNoWindow_SetType(self->dialog, 0);
        break;
    /* The card was bought, so the cards and the money go into the save slot now. */
    case 5:
        CCardShop_SetDialogText(self, CScrollList_GetCursorItem(self->scrollList), 1);
        CCardShop_StoreToSave(self);
        CYesNoWindow_SetType(self->dialog, 1);
        break;
    case 6:
        CCardShop_SetDialogText(self, 0, 0);
        CYesNoWindow_SetType(self->dialog, 1);
        break;
    }
    self->state = state;
}
