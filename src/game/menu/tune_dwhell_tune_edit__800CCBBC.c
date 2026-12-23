/* game/menu/tune_dwhell_tune_edit__800CCBBC.c: CDwhellTuneEditMain_ExecSlots. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CCBBC size 0x5FC tested: input state 0: slot cursor, change type/paint with left/right, remove card | live: off: d-pad ignored on the slot screen */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
extern "C" {
typedef struct TuneRecipe {
    s32 bike;                   /* 0x00 */
    s32 slotCount;              /* 0x04 */
    s16 *cards;                 /* 0x08 -1: empty slot */
    void *bikeParam;            /* 0x0C receives the result of GameData_CalcBikeParam */
    u32 ownedBikes;             /* 0x10 */
    const char *name;           /* 0x14 */
} TuneRecipe; /* size 0x18 */
typedef struct TuneEditMain {
    void **vtable;              /* 0x000 */
    CTextPaneSet *cardPanes;    /* 0x004 */
    struct TuneView *view;      /* 0x008 */
    void *cardListPanel;        /* 0x00C */
    CCardDetailPanel *detail;   /* 0x010 */
    u8 state;                   /* 0x014 */
    u8 unk15;
    s8 slot;                    /* 0x016 */
    u8 unk17;
    s32 unk18;
    CCardSet *cardSet;          /* 0x01C */
    CScrollList *scrollList;    /* 0x020 */
    u8 tab;                     /* 0x024 */
    CTextPaneSet *panes;        /* 0x028 */
    TuneRecipe recipe;          /* 0x02C */
    s32 unk44;
    const char *helpText[2];    /* 0x048 */
    const char *helpTextClassic[2]; /* 0x050 */
    CButtonGuide *buttonGuide;  /* 0x058 */
    s8 bikeCursor;              /* 0x05C */
    s32 bikeCount;              /* 0x060 */
    s16 slotCount;              /* 0x064 */
    s16 bikes[16];              /* 0x066 */
    const char *bikeNames[16];  /* 0x088 */
    u8 unkC8[0x25C];
    u8 classicHelp;             /* 0x324 */
    s32 helpIndex;              /* 0x328 */
} TuneEditMain;
typedef struct GameDataPad {
    u8 unk0[0x7B35];
    u8 modified;                /* 0x7B35 */
    u8 player;                  /* 0x7B36 0: first player */
    s32 pad;                    /* 0x7B38 */
} GameDataPad;
extern GameDataPad *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
extern void *gCardInfo;
extern void *gCardInfoWindow;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_HasClassic(void *self, s32 pad);
s32 Pad_HasNunchuk(void *self, s32 pad);
void SoundManager_Play(void *self, u32 soundId, void **handle, s32 loop, s32 a, f32 volume, f32 pitch);
void MenuData_SetHelpText(void *self, const char *text);
void *CardInfo_GetCard(void *self, s32 card);
s32 CCardSet_GetStockCount(CCardSet *self, s32 card);
s32 CCardSet_GetDeckCount(CCardSet *self, s32 card);
void CCardInfoWindow_Open(void *self, void *card, s32 ownedCount, u8 isNew);
void CScrollList_Down(CScrollList *self);
void CScrollList_Up(CScrollList *self);
void CScrollList_Set(CScrollList *self, s32 *items, s32 count, s32 visible, s32 emptyValue);
s32 CScrollList_NextVisible(CScrollList *self);
s32 CScrollList_GetCursorItem(CScrollList *self);
s16 CScrollList_GetCursorIndex(CScrollList *self);
void CCardListPanel_SetTab(void *self, u8 tab);
void CCardListPanel_SetTabCount(void *self, u8 tab, s32 count);
void CCardListPanel_ClearSlots(void *self);
void CCardListPanel_SetSlotCard(void *self, u8 slot, s32 card, s32 deckCount, s32 stockCount, s32 showLock, s32 isNew, s32 isLocked);
s32 CCardListPanel_SetCursor(void *self, u8 slot, s32 card);
void CCardListPanel_SetScrollRate(void *self, s32 position, s32 count);
s32 CCardListPanel_GetSlotLock(void *self, u8 slot);
#define PAD_LEFT 0x1
#define PAD_RIGHT 0x2
#define PAD_DOWN 0x4
#define PAD_UP 0x8
#define PAD_B 0x400
#define PAD_A 0x800
#define PAD_INFO 0x2000
#define PAD_TAB 0x4000
/* The tuning part of a save slot (starts at the name of the player). */
typedef struct TuneProfile {
    u8 unk0[0x40];
    s32 bike;                   /* 0x40 */
    u8 unk44[4];
    u32 ownedBikes;             /* 0x48 */
    s16 slotCount;              /* 0x4C */
    s16 parts[5];               /* 0x4E cards of the chosen bike */
    s16 partSets[16][5];        /* 0x58 cards of each bike */
    s16 bikeParam[5];           /* 0xF8 */
    u8 unk102[0x29E];
    s16 helmet;                 /* 0x3A0 */
    s16 suit;                   /* 0x3A2 */
} TuneProfile;
typedef struct TuneSaveSlot {
    s16 id;
    u8 used;
    TuneProfile profile;        /* 0x4 */
} TuneSaveSlot;
typedef struct TuneView {
    u8 unk0[0x104];
    s32 cards[5];               /* 0x104 */
} TuneView;
void CDwhellTuneView_PlayArrow(TuneView *self, s32 isUp);
void CDwhellTuneView_RemoveCard(TuneView *self, u8 slot);
void CDwhellTuneView_SetCursor(TuneView *self, u8 slot);
void CDwhellTuneView_SetBike(TuneView *self, s32 bike, s16 helmet, s16 suit, const void *bikeParam, const char *name);
void CDwhellTuneView_SetStatusGauge(TuneView *self, u32 gauge, s32 value);
void CDwhellTuneEditMain_SetState(TuneEditMain *self, u8 state);
void CDwhellTuneEditMain_SetRecipe(TuneEditMain *self, const TuneRecipe *recipe, CCardSet *cardSet);
void GameData_CalcBikeParam(GameDataPad *self, s16 *param, s16 bike, s16 *cards, u32 ownedBikes);
TuneSaveSlot *GameData_GetActiveSlot(GameDataPad *self);

static inline s32 GameData_GetPad(GameDataPad *self) {
    return self->pad;
}

/* Input while the player looks through the slots of a bike. */
void CDwhellTuneEditMain_ExecSlots(TuneEditMain *self) {
    void *pads = g_padManager;
    s32 pad = GameData_GetPad(gGameData);
    s16 *cards;
    s8 oldSlot = self->slot;
    s8 oldBike = self->bikeCursor;

    if (Pad_IsRepeat(pads, pad, PAD_LEFT)) {
        self->slot--;
        gGameData->modified = 1;
    } else if (Pad_IsRepeat(pads, pad, PAD_RIGHT)) {
        self->slot++;
        gGameData->modified = 1;
    } else if (Pad_IsRepeat(pads, pad, PAD_UP)) {
        if (!gGameData->player) {
            self->bikeCursor--;
            CDwhellTuneView_PlayArrow(self->view, 1);
            gGameData->modified = 1;
        }
    } else if (Pad_IsRepeat(pads, pad, PAD_DOWN)) {
        if (!gGameData->player) {
            self->bikeCursor++;
            CDwhellTuneView_PlayArrow(self->view, 0);
            gGameData->modified = 1;
        }
    } else if (Pad_IsTrig(pads, pad, PAD_A)) {
        CDwhellTuneEditMain_SetState(self, 1);
        gGameData->modified = 1;
    } else if (Pad_IsTrig(pads, pad, PAD_INFO)) {
        CDwhellTuneView_RemoveCard(self->view, self->slot);
        if (self->recipe.cards != NULL && self->recipe.bikeParam != NULL) {
            TuneView *view = self->view;

            self->recipe.cards[0] = view->cards[0];
            self->recipe.cards[1] = view->cards[1];
            self->recipe.cards[2] = view->cards[2];
            self->recipe.cards[3] = view->cards[3];
            self->recipe.cards[4] = view->cards[4];
            GameData_CalcBikeParam(gGameData, (s16 *)self->recipe.bikeParam, self->recipe.bike, self->recipe.cards, self->recipe.ownedBikes);
        }
        gGameData->modified = 1;
    } else if (Pad_IsTrig(pads, pad, PAD_B)) {
        TuneProfile *profile = &GameData_GetActiveSlot(gGameData)->profile;
        s32 bike = self->bikes[self->bikeCursor];

        profile->parts[0] = self->recipe.cards[0];
        profile->parts[1] = self->recipe.cards[1];
        profile->parts[2] = self->recipe.cards[2];
        profile->parts[3] = self->recipe.cards[3];
        profile->parts[4] = self->recipe.cards[4];
        profile->partSets[bike][0] = profile->parts[0];
        profile->partSets[bike][1] = profile->parts[1];
        profile->partSets[bike][2] = profile->parts[2];
        profile->partSets[bike][3] = profile->parts[3];
        profile->partSets[bike][4] = profile->parts[4];
        CDwhellTuneEditMain_SetState(self, 4);
        SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }

    if (oldSlot != self->slot) {
        u8 slotCount = self->recipe.slotCount;

        if (slotCount <= 5 && slotCount != 0) {
            if (self->slot <= 0) {
                self->slot = 0;
            } else if (self->slot >= slotCount) {
                self->slot = slotCount - 1;
            }
            if (oldSlot != self->slot) {
                CDwhellTuneView_SetCursor(self->view, self->slot);
                SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        }
    }

    if (oldBike != self->bikeCursor) {
        if (self->bikeCursor < 0 || self->bikeCursor >= self->bikeCount) {
            if (self->bikeCursor < 0) {
                self->bikeCursor = self->bikeCount - 1;
            } else if (self->bikeCursor >= self->bikeCount) {
                self->bikeCursor = 0;
            }
        }
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
        self->slot = 0;
        CDwhellTuneView_SetCursor(self->view, 0);

        TuneProfile *profile = &GameData_GetActiveSlot(gGameData)->profile;
        GameDataPad *gameData = gGameData;
        {
            s32 bike = self->bikes[oldBike];
            TuneView *view = self->view;

            for (s32 i = 0; i < 5; i++) {
                profile->parts[i] = view->cards[i];
            }
            for (s32 i = 0; i < 5; i++) {
                profile->partSets[bike][i] = profile->parts[i];
            }
        }
        {
            s16 bikeParam[5];
            s16 bike = self->bikes[self->bikeCursor];
            cards = profile->partSets[bike];
            TuneRecipe *recipe = &self->recipe;

            GameData_CalcBikeParam(gameData, bikeParam, bike, cards, profile->ownedBikes);
            CDwhellTuneView_SetBike(self->view, bike, profile->helmet, profile->suit, bikeParam, self->bikeNames[self->bikeCursor]);
            self->slotCount = bikeParam[4];
            profile->bike = self->bikes[self->bikeCursor];
            profile->slotCount = self->slotCount;
            for (s32 i = 0; i < 5; i++) {
                profile->parts[i] = cards[i];
            }
            recipe->bike = profile->bike;
            recipe->slotCount = self->slotCount;
            recipe->bikeParam = profile->bikeParam;
            for (s32 i = 0; i < 5; i++) {
                recipe->cards[i] = profile->parts[i];
            }
            recipe->name = self->bikeNames[self->bikeCursor];
            CDwhellTuneEditMain_SetRecipe(self, recipe, self->cardSet);
        }
    }
    CDwhellTuneView_SetStatusGauge(self->view, 0, ((s16 *)self->recipe.bikeParam)[0]);
    CDwhellTuneView_SetStatusGauge(self->view, 1, ((s16 *)self->recipe.bikeParam)[1]);
    CDwhellTuneView_SetStatusGauge(self->view, 2, ((s16 *)self->recipe.bikeParam)[2]);
}
}
#pragma cplusplus reset
