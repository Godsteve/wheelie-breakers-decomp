/* game/menu/tune_dekki_tune_menu_view__800D5950.c: CDekkiTuneMenuView_MoveCursor. Belongs to game/menu/tune_dekki_tune_menu_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D5950 size 0x108 proven: a1 is up/down button bit, wraps 5 items, sound 4fb */
#include "wb/menu.h"

typedef struct MenuView {
    u8 unk0[0x100];
    s32 cursor;                 /* 0x100 */
    u8 unk104[0x144];
    const char *texts[10];      /* 0x248 the last five are the help lines */
} MenuView;
extern void *gMenuData;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
void MenuData_SetHelpText(void *self, const char *text);
void CDekkiTuneMenuView_SetButtonState(MenuView *self, s32 button, s32 state);

/* Moves the cursor of the deck tuning menu (8 = up, 4 = down) with a sound, changes the help line and returns
 * the new cursor. The five entries form a ring. */
s32 CDekkiTuneMenuView_MoveCursor(MenuView *self, s32 buttons) {
    /* old button: not chosen */
    CDekkiTuneMenuView_SetButtonState(self, self->cursor, 1);
    switch (buttons) {
    case 8:
        self->cursor--;
        break;
    case 4:
        self->cursor++;
        break;
    }
    /* go round at both ends */
    if (self->cursor > 4) {
        self->cursor = self->cursor % 5;
    } else if (self->cursor < 0) {
        self->cursor += 5;
    }
    /* the help texts follow the five button texts */
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 5]);
    CDekkiTuneMenuView_SetButtonState(self, self->cursor, 0);
    SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    return self->cursor;
}
