/* game/menu/tune_dwhell_tune_edit__800CC9E4.c: CDwhellTuneEditMain_Exec. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CC9E4 size 0x1D8 proven: vtable slot +0c of RTTI class CDwhellTuneEditMain */
#include "wb/menu.h"

s32 CDwhellTuneView_IsSetEffectActive(void *arg0);
s32 CScrollList_GetCursorItem(CScrollList *self);
typedef struct TuneEditParam {
    /* 0x00 */ s32 bikeId;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s16 *status;
    /* 0x0C */ void *cards;
    /* 0x10 */ s32 cardCount;
    /* 0x14 */ s32 unk14;
} TuneEditParam;

typedef struct TuneEditMain {
    /* 0x000 */ void **vtable;
    /* 0x004 */ CTextPaneSet *cardPanes;
    /* 0x008 */ struct TuneView *view;
    /* 0x00C */ void *cardListView;
    /* 0x010 */ CCardDetailPanel *detail;
    /* 0x014 */ u8 state;
    /* 0x015 */ u8 unk15;
    /* 0x016 */ u8 slot;
    /* 0x017 */ u8 unk17;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ CCardSet *cardSet;
    /* 0x020 */ CScrollList *scrollList;
    /* 0x024 */ u8 unk24;
    /* 0x028 */ CTextPaneSet *panes;
    /* 0x02C */ TuneEditParam param;
    /* 0x044 */ s32 unk44;
    /* 0x048 */ const char *helpText[2];
    /* 0x050 */ const char *helpTextClassic[2];
    /* 0x058 */ CButtonGuide *buttonGuide;
    /* 0x05C */ u8 unk5C;
    /* 0x05D */ u8 unk5D[0x2C7];
    /* 0x324 */ u8 classicHelp;
    /* 0x328 */ s32 helpIndex;
} TuneEditMain;

typedef struct TuneView {
    /* 0x000 */ u8 unk0[0x104];
    /* 0x104 */ s32 status[5];
} TuneView;

typedef struct GameDataPad {
    /* 0x0000 */ u8 unk0[0x7B38];
    /* 0x7B38 */ s32 pad;
} GameDataPad;

extern void *gCardInfoWindow;
extern GameDataPad *gGameData;
extern void *gMenuData;
extern void *gSoundManager;
extern void *g_padManager;
s32 Pad_HasClassic(void *self, s32 pad);
void MenuData_SetHelpText(void *self, const char *text);
s32 CCardInfoWindow_Exec(void *self);
void CDwhellTuneEditMain_ExecSlots(TuneEditMain *self);
void CDwhellTuneEditMain_ExecCardList(TuneEditMain *self);
void CDwhellTuneView_SetCard(TuneView *self, u8 slot, u8 cardId);
void GameData_CalcBikeParam(void *self, void *cards, s16 bikeId, s16 *status, u32 cardCount);
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

/* Runs the Duel Runner tuning screen for one frame. The states are 0 choose a slot, 1 choose a card, 2 card
 * window, 3 the card is being put in, 4 end. Returns 0 only in state 4. */
s32 CDwhellTuneEditMain_Exec(TuneEditMain *self) {
    TuneView *view;

    /* When the controller type changes, the help line changes with it. */
    if (Pad_HasClassic(g_padManager, gGameData->pad) != 0) {
        if (!self->classicHelp) {
            MenuData_SetHelpText(gMenuData, self->helpTextClassic[self->helpIndex]);
            self->classicHelp = 1;
        }
    } else if (self->classicHelp) {
        MenuData_SetHelpText(gMenuData, self->helpText[self->helpIndex]);
        self->classicHelp = 0;
    }
    switch (self->state) {
    case 0:
        CDwhellTuneEditMain_ExecSlots(self);
        break;
    case 1:
        CDwhellTuneEditMain_ExecCardList(self);
        break;
    /* The card window handles its own input; afterwards back to the card list. */
    case 2:
        if (CCardInfoWindow_Exec(gCardInfoWindow) == 0) {
            CDwhellTuneEditMain_SetState(self, 1);
        }
        break;
    /* Wait until the effect of putting the card in is over. */
    case 3:
        if (CDwhellTuneView_IsSetEffectActive(self->view) == 0) {
            CDwhellTuneView_SetCard(self->view, self->slot, CScrollList_GetCursorItem(self->scrollList));
            /* Work out the values of the Duel Runner again with the new card; the list in param.status (card ids) is first copied from the slots of the view. */
            if (self->param.status != NULL && self->param.cards != NULL) {
                view = self->view;
                self->param.status[0] = view->status[0];
                self->param.status[1] = view->status[1];
                self->param.status[2] = view->status[2];
                self->param.status[3] = view->status[3];
                self->param.status[4] = view->status[4];
                GameData_CalcBikeParam(gGameData, self->param.cards, self->param.bikeId, self->param.status, self->param.cardCount);
            }
            SoundManager_Play(gSoundManager, 0x4F7, 0, 0, 0, lbl_803B2FA8, 1.0f);
            CDwhellTuneEditMain_SetState(self, 0);
        }
        break;
    case 4:
        return 0;
    }
    return 1;
}
