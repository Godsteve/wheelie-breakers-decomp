/* game/race2/menu_main_menu_task__8008BA50.c: MainMenu_UpdateSelect. Belongs to game/race2/menu_main_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008BA50 size 0x184 proven: cursor and decide input */
#include "wb/race2.h"

#pragma use_lmw_stmw off
extern void *gSoundManager;
void SoundManager_Play(void *self, u32 seId, void *owner, s32 loop, s32 playParam, f32 volume, f32 pitch);
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
extern GameData *gGameData;
extern void *g_padManager;
typedef struct MainMenu {
    MenuData *menuData; /* 0x0 */
    void *disp; /* 0x4 */
    s32 state; /* 0x8 */
    s32 cursor; /* 0xC */
    s32 unk10; /* 0x10 */
    const char *helpText[7]; /* 0x14 title first, then one per button */
    u8 decided; /* 0x30 */
} MainMenu;
s32 MainMenuDisp_IsButtonAnmEnd(void *self, s32 button);
void MainMenuDisp_SetButtonState(void *self, s32 button, s32 state);
s32 MainMenuDisp_MoveCursor(void *self, s32 direction);
void MainMenuDisp_Update(void *self);
void MenuData_SetHelpText(MenuData *self, const char *text);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);

/* Lets the player move through the main menu and choose an entry. Returns 0 once the choice is made and the
 * button animation is over. */
s32 MainMenu_UpdateSelect(MainMenu *self) {
    s32 pad;
    void *padManager = g_padManager;
    s32 result = 1;
    s32 moved = 0;

    pad = gGameData->mainPad;
    /* Already chosen: only wait for the button animation. */
    if (self->decided != 0) {
        if (MainMenuDisp_IsButtonAnmEnd(self->disp, self->cursor) != 0) {
            result = 0;
            self->decided = 0;
            MainMenuDisp_SetButtonState(self->disp, self->cursor, 0);
        }
        return result;
    }
    /* Pad bits: 8 up, 4 down, 0x800 A. */
    if (Pad_IsRepeat(padManager, pad, 8) != 0) {
        self->cursor = MainMenuDisp_MoveCursor(self->disp, 8);
        moved = 1;
    } else if (Pad_IsRepeat(padManager, pad, 4) != 0) {
        self->cursor = MainMenuDisp_MoveCursor(self->disp, 4);
        moved = 1;
    } else if (Pad_IsTrig(padManager, pad, 0x800) != 0) {
        self->decided = 1;
        SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
        MainMenuDisp_SetButtonState(self->disp, self->cursor, 2);
    }
    if (moved != 0) {
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }
    /* The help line follows the cursor. */
    MenuData_SetHelpText(self->menuData, self->helpText[self->cursor + 1]);
    MainMenuDisp_Update(self->disp);
    return 1;
}
