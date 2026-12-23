/* game/menu/tune_destiny_draw__800DB5D0.c: CDestinyDraw_Exec. Belongs to game/menu/tune_destiny_draw.c, kept apart because its declarations differ from its neighbours'. */
/* 800DB5D0 size 0x2B0 tested: state switch, confirm dialog | live: off: the cursor in the Destiny Draw setting does not move */
#include "wb/menu.h"

s32 CYesNoWindow_IsDecideEnd(void *arg0);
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
    /* 0x10 */ u8 cursor;
    /* 0x11 */ u8 dialogCursor;
    /* 0x12 */ u8 unk12[6];
    /* 0x18 */ CTextPaneSet *panes;
    /* 0x1C */ Deck *deck;
    /* 0x20 */ void *res;
    /* 0x24 */ s32 title;
    /* 0x28 */ s32 helpText;
} DestinyDraw;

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

extern void *gCardInfoWindow;
s32 CCardInfoWindow_Exec(void *self);
void CYesNoWindow_SetCursor(void *self, u8 cursor, s32 playSound);

/* Runs one frame of the Destiny Draw setting screen. state: 2 choose a card, 3 Card Details page, 4 yes/no
 * question, 5 message after the choice, 6 leave. Returns 0 when the screen is left. */
s32 CDestinyDraw_Exec(DestinyDraw *self) {
    void *padManager;
    u8 nextState;

    /* wait for the button animation of the window, then change the state */
    if (self->waiting == 1) {
        switch (self->waitType) {
        case 1:
            if (CYesNoWindow_IsDecideEnd(self->dialog) != 0) {
                CDestinyDraw_SetState(self, self->nextState);
            }
            break;
        }
        return 1;
    }
    switch (self->state) {
    case 2:
        CDestinyDraw_ExecSelect(self);
        break;
    case 3:
        /* details page closed: back to the cards */
        if (CCardInfoWindow_Exec(gCardInfoWindow) == 0) {
            CDestinyDraw_SetState(self, 2);
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
        break;
    case 4:
        padManager = g_padManager;
        if (Pad_IsRepeat(padManager, gGameData->pad, 1) != 0) {
            /* question: left and right move between Yes (0) and No (1) */
            self->dialogCursor--;
            if ((s8)self->dialogCursor < 0) {
                self->dialogCursor = 1;
            }
            CYesNoWindow_SetCursor(self->dialog, self->dialogCursor, 1);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 2) != 0) {
            self->dialogCursor++;
            if ((s8)self->dialogCursor > 1) {
                self->dialogCursor = 0;
            }
            CYesNoWindow_SetCursor(self->dialog, self->dialogCursor, 1);
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            /* Yes stores the card (state 5), No goes back to the cards */
            nextState = 2;
            if ((s8)self->dialogCursor == 0) {
                nextState = 5;
            }
            CYesNoWindow_PlayDecide(self->dialog);
            self->nextState = nextState;
            self->waitType = 1;
            self->waiting = 1;
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            CDestinyDraw_SetState(self, 2);
        }
        break;
    case 5:
        /* A closes the message */
        if (Pad_IsTrig(g_padManager, gGameData->pad, 0x800) != 0) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            CYesNoWindow_PlayDecide(self->dialog);
            self->waitType = 1;
            self->nextState = 2;
            self->waiting = 1;
        }
        break;
    case 6:
        return 0;
    }
    return 1;
}
