/* game/menu/tune_dwhell_tune_edit__800CD6E4.c: CDwhellTuneEditMain_SetState. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CD6E4 size 0x208 proven: writes +14 state, title/help text */
#include "wb/menu.h"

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

typedef struct TuneEditParam {
    /* 0x00 */ s32 bikeId;
    /* 0x04 */ s32 slotCount;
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
    /* 0x044 */ const char *title;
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

extern void *gMenuData;
extern void *gTextData;
void *TextData_GetText(void *self, s32 group, s32 kind, s32 id);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpVisible(void *self, s32 visible);
void MenuData_SetHelpText(void *self, const char *text);

/* Changes the state of the Duel Runner tuning screen and sets title, help line and sound for it. Nothing
 * happens when the state stays the same. When the card list is asked for but there is no card set or the runner
 * has no slots, only the title changes and the state stays. */
void CDwhellTuneEditMain_SetState(TuneEditMain *self, u8 state) {
    if (state == self->state) {
        return;
    }
    switch (state) {
    /* Slots of the runner. The help line depends on the controller in use. */
    case 0:
        self->title = TextData_GetText(gTextData, 0x11, 1, 0x582);
        MenuData_SetTitle(gMenuData, self->title);
        MenuData_SetHelpVisible(gMenuData, 1);
        if (Pad_HasClassic(g_padManager, gGameData->pad) != 0) {
            MenuData_SetHelpText(gMenuData, self->helpTextClassic[0]);
            self->helpIndex = 0;
            self->classicHelp = 1;
        } else {
            MenuData_SetHelpText(gMenuData, self->helpText[0]);
            self->helpIndex = 0;
            self->classicHelp = 0;
        }
        break;
    /* Card list. It needs a card set and 1 to 5 slots. */
    case 1:
        self->title = TextData_GetText(gTextData, 0x11, 0, 0x1EFF);
        MenuData_SetTitle(gMenuData, self->title);
        MenuData_SetHelpVisible(gMenuData, 1);
        if (self->cardSet != NULL && (u8)self->param.slotCount <= 5 && (u8)self->param.slotCount != 0) {
            /* Coming back from the card window sounds like cancel, else like decide. */
            if (self->state == 2) {
                SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            } else {
                SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
            if (Pad_HasClassic(g_padManager, gGameData->pad) != 0) {
                MenuData_SetHelpText(gMenuData, self->helpTextClassic[1]);
                self->helpIndex = 1;
                self->classicHelp = 1;
            } else {
                MenuData_SetHelpText(gMenuData, self->helpText[1]);
                self->helpIndex = 1;
                self->classicHelp = 0;
            }
        } else {
            return;
        }
        break;
    /* The card window covers the help line. */
    case 2:
        MenuData_SetHelpVisible(gMenuData, 0);
        break;
    /* A card is being put in. */
    case 3:
        MenuData_SetHelpVisible(gMenuData, 1);
        break;
    }
    self->state = state;
}
