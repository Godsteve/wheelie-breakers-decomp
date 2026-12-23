/* game/menu/cardshop_card_shop__800CA690.c: CCardShop_Exec. Belongs to game/menu/cardshop_card_shop.c, kept apart because its declarations differ from its neighbours'. */
/* 800CA690 size 0x360 tested: state switch at +0, buy confirm dialog, returns 0 when finished | live: off: input ignored */
#include "wb/menu.h"

s32 CScrollList_GetCursorItem(CScrollList *self);
s32 CYesNoWindow_IsDecideEnd(void *arg0);
typedef struct GameDataPad {
    /* 0x0000 */ u8 unk0[0x7B35];
    /* 0x7B35 */ u8 modified;
    /* 0x7B36 */ u8 player;
    /* 0x7B37 */ u8 unk7B37;
    /* 0x7B38 */ s32 pad;
} GameDataPad;

extern GameDataPad *gGameData;
extern void *g_padManager;
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_HasClassic(void *self, s32 pad);

extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

typedef struct CardShop {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 waitType;
    /* 0x02 */ u8 nextState;
    /* 0x03 */ u8 waiting;
    /* 0x04 */ CCardSet *cardSet;
    /* 0x08 */ void *menuData;
    /* 0x0C */ CCardListPanel *listPanel;
    /* 0x10 */ void *dialog;
    /* 0x14 */ void *shopList;
    /* 0x18 */ CScrollList *scrollList;
    /* 0x1C */ u8 category;
    /* 0x1D */ u8 dialogCursor;
    /* 0x1E */ u8 unk1E[0x1A];
    /* 0x38 */ s32 money;
} CardShop;

typedef struct CardData {
    /* 0x00 */ u8 unk0[0x28];
    /* 0x28 */ s32 price;
} CardData;

extern void *gCardInfo;
extern void *gCardInfoWindow;
CardData *CardInfo_GetCard(void *self, s32 card);
s32 CCardInfoWindow_Exec(void *self);
void CCardShop_ExecSelect(CardShop *self);
void CCardShop_SetState(CardShop *self, s32 state);
void CYesNoWindow_SetCursor(void *self, u8 cursor, s32 playSound);

/* Runs the shop for one frame. The states are 2 list, 3 card window, 4 question before buying, 5 message after
 * buying, 6 not enough money, 7 end. Returns 0 only in state 7. */
s32 CCardShop_Exec(CardShop *self) {
    void *cardInfo;
    void *padManager;
    u8 nextState;

    /* Wait for the animation of the dialog button, then change to the stored state. */
    if (self->waiting == 1) {
        switch (self->waitType) {
        case 1:
            if (CYesNoWindow_IsDecideEnd(self->dialog) != 0) {
                CCardShop_SetState(self, self->nextState);
            }
            break;
        }
        return 1;
    }
    padManager = g_padManager;
    switch (self->state) {
    /* Choose a card. */
    case 2:
        CCardShop_ExecSelect(self);
        break;
    /* The card window handles its own input. */
    case 3:
        if (CCardInfoWindow_Exec(gCardInfoWindow) == 0) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            CCardShop_SetState(self, 2);
        }
        break;
    /* Yes or no; left and right move the cursor, which wraps around. */
    case 4:
        if (Pad_IsRepeat(padManager, gGameData->pad, 1) != 0) {
            self->dialogCursor--;
            if ((s8)self->dialogCursor <= -1) {
                self->dialogCursor = 1;
            }
            CYesNoWindow_SetCursor(self->dialog, self->dialogCursor, 1);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 2) != 0) {
            self->dialogCursor++;
            if ((s8)self->dialogCursor >= 2) {
                self->dialogCursor = 0;
            }
            CYesNoWindow_SetCursor(self->dialog, self->dialogCursor, 1);
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            nextState = 5;
            /* 1 is no: back to the list. Yes takes the price and adds one copy of the card. */
            if ((s32)self->dialogCursor == 1) {
                nextState = 2;
            } else {
                cardInfo = gCardInfo;
                self->money -= CardInfo_GetCard(cardInfo, CScrollList_GetCursorItem(self->scrollList))->price;
                CCardSet_AddStock(self->cardSet, CScrollList_GetCursorItem(self->scrollList), 1);
            }
            /* The state changes when the button animation is over. */
            CYesNoWindow_PlayDecide(self->dialog);
            self->nextState = nextState;
            self->waitType = 1;
            self->waiting = 1;
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            CCardShop_SetState(self, 2);
        }
        break;
    /* Bought: one press goes back to the list. */
    case 5:
        if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            CYesNoWindow_PlayDecide(self->dialog);
            self->waitType = 1;
            self->nextState = 2;
            self->waiting = 1;
            SoundManager_Play(gSoundManager, 0x4F8, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
        break;
    case 7:
        return 0;
    /* Not enough money: one press goes back to the list. */
    case 6:
        if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            CYesNoWindow_PlayDecide(self->dialog);
            self->waitType = 1;
            self->nextState = 2;
            self->waiting = 1;
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
        break;
    }
    return 1;
}
