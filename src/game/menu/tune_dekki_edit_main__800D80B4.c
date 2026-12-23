/* game/menu/tune_dekki_edit_main__800D80B4.c: CDekkiEditMain_Exec. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D80B4 size 0x1B8 proven: vtable slot +0c of RTTI class CDekkiEditMain */
#include "wb/menu.h"

extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

typedef struct EditView {
    /* 0x00 */ u8 unk0[0xDC];
    /* 0xDC */ u8 buttonState;
} EditView;

typedef struct DekkiEditMain {
    /* 0x000 */ void **vtable;
    /* 0x004 */ u8 tab;
    /* 0x005 */ u8 cursor;
    /* 0x008 */ const char *title;
    /* 0x00C */ s32 stockHelp;
    /* 0x010 */ s32 stockHelpClassic;
    /* 0x014 */ s32 deckHelp;
    /* 0x018 */ s32 deckHelpClassic;
    /* 0x01C */ s32 unk1C[2];
    /* 0x024 */ CCardSet *cardSet;
    /* 0x028 */ u8 unk28[0xC8];
    /* 0x0F0 */ EditView *messageDialog;
    /* 0x0F4 */ u8 unkF4[0x14];
    /* 0x108 */ s32 state;
} DekkiEditMain;

typedef struct GameDataPad {
    /* 0x0000 */ u8 unk0[0x7B38];
    /* 0x7B38 */ s32 pad;
} GameDataPad;

extern void *gCardInfoWindow;
extern GameDataPad *gGameData;
extern void *gMenuData;
extern void *g_padManager;
void CDekkiEditMain_ExecList(DekkiEditMain *self);
s32 CCardInfoWindow_Exec(void *self);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpVisible(void *self, s32 visible);
void MenuData_SetHelpText(void *self, const char *text);
s32 Pad_HasClassic(void *self, s32 pad);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 MenuDialogOk_IsButtonAnimEnd(void *self, s32 button);
void MenuDialogOk_SetButtonState(void *self, s32 button, s32 state);

/* Runs one frame of the deck edit screen. state: 0 card list, 1 Card Details page, 2 message window, 3 the
 * window is closing. Returns 0 when state is 4 (leave the screen). */
s32 CDekkiEditMain_Exec(DekkiEditMain *self) {
    const char *help;
    void *padManager;

    switch (self->state) {
    case 0:
        CDekkiEditMain_ExecList(self);
        break;
    case 1:
        /* details page closed: back to the list with title and help line */
        if (CCardInfoWindow_Exec(gCardInfoWindow) == 0) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            self->state = 0;
            self->messageDialog->buttonState = 0;
            MenuData_SetTitle(gMenuData, self->title);
            MenuData_SetHelpVisible(gMenuData, 1);
            padManager = g_padManager;
            help = 0;
            /* help line for the shown source (0 deck, 1 trunk), with another text for the Classic Controller */
            switch (self->cardSet->source) {
            case 0:
                help = self->stockHelp;
                if (Pad_HasClassic(padManager, gGameData->pad) != 0) {
                    help = self->stockHelpClassic;
                }
                break;
            case 1:
                help = self->deckHelp;
                if (Pad_HasClassic(padManager, gGameData->pad) != 0) {
                    help = self->deckHelpClassic;
                }
                break;
            }
            MenuData_SetHelpText(gMenuData, help);
        }
        break;
    case 2:
        /* A closes the message */
        if (Pad_IsTrig(g_padManager, gGameData->pad, 0x800) != 0) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            MenuDialogOk_SetButtonState(self->messageDialog, 0, 2);
            self->state = 3;
        }
        break;
    case 3:
        /* wait for the button animation */
        if (MenuDialogOk_IsButtonAnimEnd(self->messageDialog, 0) != 0) {
            self->state = 0;
        }
        break;
    }
    return self->state != 4;
}
