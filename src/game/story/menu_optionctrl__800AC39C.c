/* game/story/menu_optionctrl__800AC39C.c: OptionCtrl_Input. Belongs to game/story/menu_optionctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800AC39C size 0x84C tested: reads pad trigger/repeat, moves the cursor, plays 4FB/4FC/4F9; class name invented | live: off returning 1: keys ignored */
#include "wb/story.h"

typedef struct GameDataMenu {
    u8 unk0[0x7B35];
    u8 changed; /* 0x7B35: settings differ from the save file */
    u8 unk7B36[2];
    s32 padChannel; /* 0x7B38: controller that runs the menus */
} GameDataMenu;
extern GameDataMenu *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */

typedef struct OptionSoundLimits {
    u8 unk0[0x238];
    u8 atMax; /* 0x238 */
    u8 atMin; /* 0x239 */
} OptionSoundLimits;

typedef struct OptionCtrlMenu {
    void *menuBase; /* 0x000 */
    void *topView; /* 0x004 */
    OptionSoundLimits *soundView; /* 0x008 */
    void *destinyDrawView; /* 0x00C */
    u8 unk10[0x4];
    void *editView; /* 0x014 */
    void *dsLinkView; /* 0x018 */
    u8 unk1C[0x4];
    void *summonCameraView; /* 0x020 */
    u8 unk24[0x4];
    s32 page; /* 0x028: 0 top, 1 sound, 2 edit, 3 destiny draw, 4 summon camera, 5 DS link */
    s32 cursor; /* 0x02C */
    u8 unk30[0x4];
    void *title; /* 0x034 */
    u8 topActive; /* 0x038 */
} OptionCtrlMenu;

#pragma cplusplus on
extern "C" {
s32 Pad_IsRepeat(void *self, s32 channel, u32 buttons);
s32 Pad_IsTrig(void *self, s32 channel, u32 buttons);
void MenuData_SetTitle(void *self, void *text);
void MenuData_SetHelpText(void *self, void *text);
void SoundManager_Play(void *manager, s32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
s32 GameData_CheckUnlocks(void *self, s32 kind, s32 unlockId);
void OptionTopView_Update(void *self);
void OptionSoundView_Update(void *self);
s32 OptionTopView_MoveCursor(void *self, s32 button);
void OptionSoundView_SetCursorState(void *self, s32 state);
void OptionSoundView_SetGuideVisible(void *self, s32 active);
void OptionSoundView_ShowHelp(void *self);
void OptionEditView_SetCursorState(void *self, s32 state);
void OptionEditView_SetGuideVisible(void *self, s32 active);
void OptionEditView_ShowHelp(void *self);
void OptionDestinyDrawView_SetCursorState(void *self, s32 state);
void OptionDestinyDrawView_SetGuideVisible(void *self, s32 active);
void OptionDestinyDrawView_ShowHelp(void *self);
void OptionSummonCameraView_SetFocus(void *self, s32 state);
void OptionSummonCameraView_SetGuideVisible(void *self, s32 active);
void OptionSummonCameraView_UpdateHelp(void *self);
void OptionDsLinkView_Begin(void *self);
void OptionDsLinkView_SetGuideVisible(void *self, s32 active);
s32 OptionSoundView_MoveCursor(void *self, s32 button);
s32 OptionEditView_MoveCursor(void *self, s32 button);
s32 OptionDestinyDrawView_MoveCursor(void *self, s32 button);
void OptionDestinyDrawView_StoreToProfile(void *self);
void OptionDestinyDrawView_LoadFromProfile(void *self);
s32 OptionSummonCameraView_OnKey(void *self, s32 button);
void OptionSummonCameraView_WriteToSave(void *self);
void OptionSummonCameraView_SyncFromSave(void *self);
s32 OptionDsLinkView_Update(void *self);
s32 OptionDsLinkView_GetResult(void *self);

/* Returns 0 when the option screen is to close. */
s32 OptionCtrl_Input(OptionCtrlMenu *self) {
    MenuData_SetTitle(self->menuBase, self->title);
    s32 channel = gGameData->padChannel;
    void *pad = g_padManager;
    s32 isOpen = 1;
    s32 sound = 0; /* 1 move, 2 decide, 3 cancel */

    switch (self->page) {
    case 0:
        if (Pad_IsRepeat(pad, channel, 8)) {
            self->cursor = OptionTopView_MoveCursor(self->topView, 8);
            sound = 1;
        } else if (Pad_IsRepeat(pad, channel, 4)) {
            self->cursor = OptionTopView_MoveCursor(self->topView, 4);
            sound = 1;
        } else if (Pad_IsTrig(pad, channel, 0x800)) {
            self->topActive = 0;
            self->page = self->cursor + 1;
            OptionTopView_MoveCursor(self->topView, 0x800);
            switch (self->page) {
            case 1:
                OptionSoundView_SetCursorState(self->soundView, 0);
                OptionSoundView_SetGuideVisible(self->soundView, 1);
                OptionSoundView_ShowHelp(self->soundView);
                break;
            case 2:
                OptionEditView_SetCursorState(self->editView, 0);
                OptionEditView_SetGuideVisible(self->editView, 1);
                OptionEditView_ShowHelp(self->editView);
                break;
            case 3:
                OptionDestinyDrawView_SetCursorState(self->destinyDrawView, 0);
                OptionDestinyDrawView_SetGuideVisible(self->destinyDrawView, 1);
                OptionDestinyDrawView_ShowHelp(self->destinyDrawView);
                break;
            case 4:
                OptionSummonCameraView_SetFocus(self->summonCameraView, 0);
                OptionSummonCameraView_SetGuideVisible(self->summonCameraView, 1);
                OptionSummonCameraView_UpdateHelp(self->summonCameraView);
                break;
            case 5:
                OptionDsLinkView_Begin(self->dsLinkView);
                OptionDsLinkView_SetGuideVisible(self->dsLinkView, 1);
                break;
            }
            sound = 2;
        } else if (Pad_IsTrig(pad, channel, 0x400)) {
            isOpen = 0;
            sound = 3;
        }
        break;
    case 1:
        if (Pad_IsRepeat(pad, channel, 8)) {
            self->cursor = OptionSoundView_MoveCursor(self->soundView, 8);
            sound = 1;
        } else if (Pad_IsRepeat(pad, channel, 4)) {
            self->cursor = OptionSoundView_MoveCursor(self->soundView, 4);
            sound = 1;
        } else if (Pad_IsRepeat(pad, channel, 1)) {
            self->cursor = OptionSoundView_MoveCursor(self->soundView, 1);
            if (!self->soundView->atMax && !self->soundView->atMin) {
                sound = 1;
            }
        } else if (Pad_IsRepeat(pad, channel, 2)) {
            self->cursor = OptionSoundView_MoveCursor(self->soundView, 2);
            if (!self->soundView->atMax && !self->soundView->atMin) {
                sound = 1;
            }
        } else if (Pad_IsTrig(pad, channel, 0x800)) {
        } else if (Pad_IsTrig(pad, channel, 0x400)) {
            self->page = 0;
            self->cursor = 0;
            MenuData_SetHelpText(self->menuBase, NULL);
            self->topActive = 1;
            OptionSoundView_SetCursorState(self->soundView, 2);
            OptionSoundView_SetGuideVisible(self->soundView, 0);
            sound = 3;
            OptionTopView_MoveCursor(self->topView, 0x400);
        }
        break;
    case 2:
        if (Pad_IsRepeat(pad, channel, 8)) {
            self->cursor = OptionEditView_MoveCursor(self->editView, 8);
            sound = 1;
        } else if (Pad_IsRepeat(pad, channel, 4)) {
            self->cursor = OptionEditView_MoveCursor(self->editView, 4);
            sound = 1;
        } else if (Pad_IsTrig(pad, channel, 0x800)) {
            self->cursor = OptionEditView_MoveCursor(self->editView, 0x800);
            sound = 2;
            gGameData->changed = 1;
        } else if (Pad_IsTrig(pad, channel, 0x400)) {
            self->page = 0;
            self->cursor = 1;
            MenuData_SetHelpText(self->menuBase, NULL);
            self->topActive = 1;
            OptionEditView_SetCursorState(self->editView, 2);
            OptionEditView_SetGuideVisible(self->editView, 0);
            sound = 3;
            OptionTopView_MoveCursor(self->topView, 0x400);
        }
        break;
    case 3:
        if (Pad_IsRepeat(pad, channel, 8)) {
            self->cursor = OptionDestinyDrawView_MoveCursor(self->destinyDrawView, 8);
            sound = 1;
        } else if (Pad_IsRepeat(pad, channel, 4)) {
            self->cursor = OptionDestinyDrawView_MoveCursor(self->destinyDrawView, 4);
            sound = 1;
        } else if (Pad_IsTrig(pad, channel, 0x800)) {
            self->cursor = OptionDestinyDrawView_MoveCursor(self->destinyDrawView, 0x800);
            OptionDestinyDrawView_StoreToProfile(self->destinyDrawView);
            self->page = 0;
            self->cursor = 2;
            MenuData_SetHelpText(self->menuBase, NULL);
            self->topActive = 1;
            OptionDestinyDrawView_SetGuideVisible(self->destinyDrawView, 0);
            OptionDestinyDrawView_LoadFromProfile(self->destinyDrawView);
            OptionTopView_MoveCursor(self->topView, 0x400);
            gGameData->changed = 1;
            sound = 2;
        } else if (Pad_IsTrig(pad, channel, 0x400)) {
            self->page = 0;
            self->cursor = 2;
            MenuData_SetHelpText(self->menuBase, NULL);
            self->topActive = 1;
            OptionDestinyDrawView_SetGuideVisible(self->destinyDrawView, 0);
            OptionDestinyDrawView_LoadFromProfile(self->destinyDrawView);
            sound = 3;
            OptionTopView_MoveCursor(self->topView, 0x400);
        }
        break;
    case 4:
        if (Pad_IsRepeat(pad, channel, 8)) {
            self->cursor = OptionSummonCameraView_OnKey(self->summonCameraView, 8);
            sound = 1;
        } else if (Pad_IsRepeat(pad, channel, 4)) {
            self->cursor = OptionSummonCameraView_OnKey(self->summonCameraView, 4);
            sound = 1;
        } else if (Pad_IsTrig(pad, channel, 0x800)) {
            self->cursor = OptionSummonCameraView_OnKey(self->summonCameraView, 0x800);
            OptionSummonCameraView_WriteToSave(self->summonCameraView);
            self->page = 0;
            self->cursor = 3;
            MenuData_SetHelpText(self->menuBase, NULL);
            self->topActive = 1;
            OptionSummonCameraView_SetGuideVisible(self->summonCameraView, 0);
            OptionSummonCameraView_SyncFromSave(self->summonCameraView);
            OptionTopView_MoveCursor(self->topView, 0x400);
            gGameData->changed = 1;
            sound = 2;
        } else if (Pad_IsTrig(pad, channel, 0x400)) {
            self->page = 0;
            self->cursor = 3;
            MenuData_SetHelpText(self->menuBase, NULL);
            self->topActive = 1;
            OptionSummonCameraView_SetGuideVisible(self->summonCameraView, 0);
            OptionSummonCameraView_SyncFromSave(self->summonCameraView);
            sound = 3;
            OptionTopView_MoveCursor(self->topView, 0x400);
        }
        break;
    case 5:
        if (OptionDsLinkView_Update(self->dsLinkView) == 0) {
            self->page = 0;
            self->cursor = 4;
            MenuData_SetHelpText(self->menuBase, NULL);
            self->topActive = 1;
            sound = 3;
            OptionTopView_MoveCursor(self->topView, 0x400);
            OptionDsLinkView_SetGuideVisible(self->dsLinkView, 0);
            if (OptionDsLinkView_GetResult(self->dsLinkView)) {
                sound = 2;
                gGameData->changed = 1;
                if (GameData_CheckUnlocks(gGameData, 0, 0x10000)) {
                    self->cursor = -2;
                    self->page = 5;
                }
            }
        }
        break;
    }
    if (sound == 1) {
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (sound == 2) {
        SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (sound == 3) {
        SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    }
    OptionSoundView_Update(self->soundView);
    OptionTopView_Update(self->topView);
    return isOpen;
}
}
#pragma cplusplus reset
