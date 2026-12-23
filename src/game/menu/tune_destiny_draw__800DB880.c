/* game/menu/tune_destiny_draw__800DB880.c: CDestinyDraw_ExecSelect. Belongs to game/menu/tune_destiny_draw.c, kept apart because its declarations differ from its neighbours'. */
/* 800DB880 size 0x3C0 proven: 5x5 card grid cursor (+-5, +-1), decide */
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

extern void *gCardInfo;
extern void *gCardInfoWindow;
void *operator_new(s32 size, s32 heap);
void *CCardThumb_ctor(void *self);
void *CCardThumb_dtor(void *self, s32 flag);
void CCardThumb_SetCard(void *self, u8 card);
void CCardThumb_SetSize(void *self, u32 size);
void CCardThumb_SetPos(void *self, void *pos);
void *CardInfo_GetCard(void *self, s32 card);
void CCardInfoWindow_Open(void *self, void *card, s32 ownedCount, u8 isNew);
void CDeckView_SetCursorCard(void *self, u8 cursor, u8 card);

/* Lets the player move over the cards of the deck in the Destiny Draw setting screen. A chooses the card,
 * button 0x2000 opens the Card Details page, B leaves. */
void CDestinyDraw_ExecSelect(DestinyDraw *self) {
    s8 oldCursor;
    void *thumb;
    u8 card;
    void *padManager = g_padManager;
    void *window;

    /* empty deck: only B works */
    if (self->deck->count == 0) {
        if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
            CDestinyDraw_SetState(self, 6);
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
        return;
    }
    oldCursor = self->cursor;
    if (Pad_IsRepeat(padManager, gGameData->pad, 4) != 0) {
        /* the cards are in rows of five: down and up move by five, left and right by one */
        self->cursor += 5;
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsRepeat(padManager, gGameData->pad, 8) != 0) {
        self->cursor -= 5;
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsRepeat(padManager, gGameData->pad, 1) != 0) {
        self->cursor--;
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsRepeat(padManager, gGameData->pad, 2) != 0) {
        self->cursor++;
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
        /* A: make a picture of the card and ask */
        self->dialogCursor = 0;
        card = self->deck->cards[self->cursor];
        if (self->thumb != NULL) {
            CCardThumb_dtor(self->thumb, 1);
            self->thumb = NULL;
        }
        thumb = operator_new(0x30, 1);
        if (thumb != NULL) {
            thumb = CCardThumb_ctor(thumb);
        }
        self->thumb = thumb;
        CCardThumb_SetCard(self->thumb, card);
        CCardThumb_SetSize(self->thumb, 2);
        CCardThumb_SetPos(self->thumb, self->thumbPos);
        CDestinyDraw_SetState(self, 4);
        SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsTrig(padManager, gGameData->pad, 0x2000) != 0) {
        /* 0x2000: details page */
        window = gCardInfoWindow;
        CCardInfoWindow_Open(window, CardInfo_GetCard(gCardInfo, self->deck->cards[self->cursor]), 1, 0);
        CDestinyDraw_SetState(self, 3);
        SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
        CDestinyDraw_SetState(self, 6);
        SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }
    /* outside the deck: take the move back */
    if (oldCursor != self->cursor) {
        if (self->cursor >= self->deck->count) {
            self->cursor = oldCursor;
        }
        if (self->cursor < 0) {
            self->cursor = oldCursor;
        }
    }
    CDeckView_SetCursorCard(self->deckView, self->cursor, self->deck->cards[self->cursor]);
}
