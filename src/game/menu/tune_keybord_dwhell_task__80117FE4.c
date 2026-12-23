/* game/menu/tune_keybord_dwhell_task__80117FE4.c: CKeybordDwhellMenu_ExecInput. Belongs to game/menu/tune_keybord_dwhell_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80117FE4 size 0x1A8 tested: pad input to the view | live: off: no key works in the Duel Runner Entry keyboard; called from Exec only */
#include "wb/menu.h"

extern u8 *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
s32 Pad_IsRepeat(void *pads, s32 pad, u32 buttons);
s32 Pad_IsTrig(void *pads, s32 pad, u32 buttons);
void SoundManager_Play(void *manager, u32 sound, void *a, s32 b, s32 c, f32 volume, f32 pitch);
char *CKeyboardWindow_GetText(void *window);
s32 CKeyboardWindow_OnKey(void *window, s32 key);
s32 CKeyboardWindow_UpdateDialog(void *window);
u8 *GameData_GetActiveSlot(void *gameData);
char *strcpy(char *dst, const char *src);

typedef struct CKeybordDwhellMenu {
    void *menuCommon;
    CKeyboardWindow *keyboard;
    s32 isRunning;
    s32 unkC;
    s32 result;
} CKeybordDwhellMenu;

/* Passes the buttons to the on-screen keyboard and stores the finished name in the save slot. Returns 0 when
 * the screen is done, else 1. result is the last answer of the keyboard, -1 when it is finished. */
s32 CKeybordDwhellMenu_ExecInput(CKeybordDwhellMenu *self) {
    const s32 pad = *(s32 *)(gGameData + 0x7B38);
    void *const pads = g_padManager;
    s32 isRunning = 1;

    /* the dialog of the keyboard ends the screen too */
    if (CKeyboardWindow_UpdateDialog(self->keyboard)) {
        isRunning = 0;
    }
    /* 8 up, 4 down, 1 left, 2 right */
    if (Pad_IsRepeat(pads, pad, 8)) {
        self->result = CKeyboardWindow_OnKey(self->keyboard, 8);
    } else if (Pad_IsRepeat(pads, pad, 4)) {
        self->result = CKeyboardWindow_OnKey(self->keyboard, 4);
    } else if (Pad_IsRepeat(pads, pad, 1)) {
        self->result = CKeyboardWindow_OnKey(self->keyboard, 1);
    } else if (Pad_IsRepeat(pads, pad, 2)) {
        self->result = CKeyboardWindow_OnKey(self->keyboard, 2);
    /* A */
    } else if (Pad_IsTrig(pads, pad, 0x800)) {
        self->result = CKeyboardWindow_OnKey(self->keyboard, 0x800);
        if (self->result == -1) {
            /* finished: +0x24 is the name of the runner, +2 marks the save slot as used */
            u8 *slot = GameData_GetActiveSlot(gGameData);
            strcpy((char *)slot + 0x24, CKeyboardWindow_GetText(self->keyboard));
            slot[2] = 1;
        }
    /* B */
    } else if (Pad_IsTrig(pads, pad, 0x400)) {
        self->result = CKeyboardWindow_OnKey(self->keyboard, 0x400);
        if (self->result == -1) {
            isRunning = 0;
        }
    }
    return isRunning;
}
