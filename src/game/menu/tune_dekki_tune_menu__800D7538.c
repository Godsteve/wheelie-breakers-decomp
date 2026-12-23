/* game/menu/tune_dekki_tune_menu__800D7538.c: CDekkiTuneMenu_ExecMenu. Belongs to game/menu/tune_dekki_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800D7538 size 0x1A4 tested: cursor and decide input of the 5 item menu | live: =1: d-pad ignored in the menu */
#include "wb/menu.h"

#define CARD_COUNT 126

typedef struct CardRecord {
    /* 0x0 */ u16 number;
    /* 0x2 */ u16 kind;     /* 0 monster, 1 magic, 2 trap */
    /* 0x4 */ u16 index;
} CardRecord;

typedef struct CardSet {
    /* 0x0000 */ void *cardInfo;
    /* 0x0004 */ CCardSetEntry entries[CARD_COUNT];
    /* 0x05EC */ CCardSetEntry backup[CARD_COUNT];
    /* 0x0BD4 */ s32 unkBD4;
    /* 0x0BD8 */ s32 deckMax;
    /* 0x0BDC */ s32 unkBDC;
    /* 0x0BE0 */ s32 deckCount;
    /* 0x0BE4 */ s32 stockCount;
    /* 0x0BE8 */ s32 backupCounts[3];
    /* 0x0BF4 */ s32 stockList[CARD_COUNT];
    /* 0x0DEC */ s32 deckList[1024];
    /* 0x1DEC */ s32 backupStockList[CARD_COUNT];
    /* 0x1FE4 */ s32 backupDeckList[1024];
    /* 0x2FE4 */ s32 viewIds[CARD_COUNT];
    /* 0x31DC */ s32 viewIndex[CARD_COUNT];     /* place in the source list */
    /* 0x33D4 */ s32 viewCount;
    /* 0x33D8 */ s32 *shownIds;
    /* 0x33DC */ s32 *shownCountA;
    /* 0x33E0 */ s32 *shownCountB;
    /* 0x33E4 */ s32 categoryCount[4];
    /* 0x33F4 */ u8 source;                     /* 0 deck, 1 stock */
    /* 0x33F5 */ u8 filter;
} CardSet; /* size 0x33F8 */

CardRecord *CardInfo_GetCard(void *self, s32 cardId);
void *memset(void *dst, s32 value, u32 size);
typedef struct GameData {
    u8 unk0[0x7B35];
    u8 modified;                /* 0x7B35 */
    u8 player;                  /* 0x7B36 */
    s32 pad;                    /* 0x7B38 */
} GameData;
extern GameData *gGameData;
extern void *g_padManager;
extern void *gMenuData;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
#pragma cplusplus on

class TuneProc {
public:
    virtual s32 waitLoad();
    virtual s32 exec();
    virtual void draw();
    virtual void release();
};

class TuneMenu : public TuneProc {
public:
    /* 0x04 */ u8 state;
    /* 0x05 */ u8 nextProcId;
    /* 0x06 */ u8 procId;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 editTab;
    /* 0x09 */ u8 editCursor;
    /* 0x0C */ TuneProc *proc;
    /* 0x10 */ CCardSet *cardSet;
    /* 0x14 */ void *menuData;
    /* 0x18 */ struct TuneMenuView *view;
    /* 0x1C */ s32 menuCursor;
    /* 0x20 */ s32 titles[7];
    /* 0x3C */ void *confirmDialog;
    /* 0x40 */ s32 dialogCursor;
    /* 0x44 */ struct MessageDialog *messageDialog;
    /* 0x48 */ s32 deckErrorText;
    /* 0x4C */ s32 confirmText[2];
};

extern "C" {
s32 CDekkiTuneMenuView_MoveCursor(struct TuneMenuView *self, s32 buttons);
void CDekkiTuneMenuView_SetCurrentState(struct TuneMenuView *self, s32 state);
void CDekkiTuneMenuView_Nop5710(struct TuneMenuView *self);
void CDekkiTuneMenu_SetProc(TuneMenu *self, s32 procId);

/* Controls the entries of the deck tuning menu: up and down move the cursor, A opens the entry, B leaves.
 * Returns 0 when the menu is left; that is refused with a message while the deck has fewer than 15 cards. */
s32 CDekkiTuneMenu_ExecMenu(TuneMenu *self) {
    void *padManager = g_padManager;

    /* 4 = down, 8 = up */
    if (Pad_IsRepeat(padManager, gGameData->pad, 4)) {
        self->menuCursor = CDekkiTuneMenuView_MoveCursor(self->view, 4);
    } else if (Pad_IsRepeat(padManager, gGameData->pad, 8)) {
        self->menuCursor = CDekkiTuneMenuView_MoveCursor(self->view, 8);
    } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800)) {
        /* screen that belongs to each menu entry */
        s32 procIds[7] = {1, 2, 3, 4, 5, 6, 0};

        CDekkiTuneMenuView_SetCurrentState(self->view, 2);
        self->nextProcId = procIds[self->menuCursor];
        self->state = 2;
        SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400)) {
        /* smallest allowed deck */
        if (((CardSet *)self->cardSet)->deckCount >= 15) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            return 0;
        }
        /* too few cards: show the message */
        CDekkiTuneMenu_SetProc(self, 8);
    }
    CDekkiTuneMenuView_Nop5710(self->view);
    return 1;
}
}
#pragma cplusplus reset
