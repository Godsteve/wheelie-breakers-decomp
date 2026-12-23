/* game/menu/menu_keyboard_task__800EE03C.c: CKeybord_ExecInput. Belongs to game/menu/menu_keyboard_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800EE03C size 0x1B4 proven: pad buttons to KeyboardWindow_OnKey */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct PadManager PadManager;
s32 Pad_IsRepeat(PadManager *pads, s32 pad, s32 button);
s32 Pad_IsTrig(PadManager *pads, s32 pad, s32 button);
char *CKeyboardWindow_GetText(void *self);
s32 CKeyboardWindow_OnKey(void *self, s32 button);
s32 CKeyboardWindow_UpdateDialog(void *self);
void GameData_ClearActiveSlot(void *self);
char *GameData_GetActiveSlot(void *self);
char *strcpy(char *dst, const char *src);
typedef struct GameData {
    u8 unk0[0x7B38];
    s32 mainPad;
} GameData;
extern GameData *gGameData;
extern PadManager *g_padManager;

typedef struct Keybord {
    /* 0x0 */ void *menuCommon;
    /* 0x4 */ void *window;
    /* 0x8 */ u8 unk8_[0x8];
    /* 0x10 */ s32 result;  /* -1: finished */
    /* 0x14 */ u8 unk14_[0xE];
    /* 0x22 */ u8 isNewProfile;
} Keybord;

static inline s32 GetMainPad(void) { return gGameData->mainPad; }
/* Passes the buttons of the main controller to the keyboard window (8 up, 4 down, 1 left, 2 right, 0x800 A,
 * 0x400 B). Returns 0 when the screen is finished, otherwise 1. */
s32 CKeybord_ExecInput(Keybord *self) {
    const s32 pad = GetMainPad();
    PadManager *pads;
    s32 running = 1;

    /* the last message was closed: finished */
    if (CKeyboardWindow_UpdateDialog(self->window)) {
        running = 0;
    }
    pads = g_padManager;
    if (Pad_IsRepeat(pads, pad, 8)) {
        self->result = CKeyboardWindow_OnKey(self->window, 8);
    } else if (Pad_IsRepeat(pads, pad, 4)) {
        self->result = CKeyboardWindow_OnKey(self->window, 4);
    } else if (Pad_IsRepeat(pads, pad, 1)) {
        self->result = CKeyboardWindow_OnKey(self->window, 1);
    } else if (Pad_IsRepeat(pads, pad, 2)) {
        self->result = CKeyboardWindow_OnKey(self->window, 2);
    } else if (Pad_IsTrig(pads, pad, 0x800)) {
        self->result = CKeyboardWindow_OnKey(self->window, 0x800);
        /* A returned -1: the player has confirmed the name, so store it */
        if (self->result == -1) {
            char *slot;

            /* a new profile starts with an empty save slot */
            if (self->isNewProfile == 1) {
                GameData_ClearActiveSlot(gGameData);
            }
            slot = GameData_GetActiveSlot(gGameData);
            strcpy(slot + 4, CKeyboardWindow_GetText(self->window));
        }
    } else if (Pad_IsTrig(pads, pad, 0x400)) {
        /* B returned -1: leave without a name */
        self->result = CKeyboardWindow_OnKey(self->window, 0x400);
        if (self->result == -1) {
            running = 0;
        }
    }
    return running;
}
