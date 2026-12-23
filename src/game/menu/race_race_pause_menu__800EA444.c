/* game/menu/race_race_pause_menu__800EA444.c: CRacePauseMenu_ExecPause. Belongs to game/menu/race_race_pause_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800EA444 size 0x1B8 tested: up/down/A/+ input, items lbl_8026FBB0 | live: off: down key does nothing in the PAUSE menu; on: it moves Back to Restart */
#include "wb/menu.h"

typedef struct PauseMenu {
    /* 0x0 */ u8 unk0_[0xD0];
    /* 0xD0 */ s32 pauseType;
    /* 0xD4 */ u8 unkD4_[0xC];
    /* 0xE0 */ s32 state;
    /* 0xE4 */ s32 cursor;
    /* 0xE8 */ s32 buttonCount;
    /* 0xEC */ u8 unkEC_[0x8];
    /* 0xF4 */ s32 result;
    /* 0xF8 */ u8 unkF8_[0x110];
    /* 0x208 */ s32 pad;
} PauseMenu;

extern s32 sPauseMenuResults[][4];
typedef struct PadManager PadManager;
extern PadManager *g_padManager;
s32 Pad_IsRepeat(PadManager *self, s32 pad, s32 button);
s32 Pad_IsTrig(PadManager *self, s32 pad, s32 button);
void CRacePauseMenu_SetState(PauseMenu *self, s32 cursor, s32 state);

/* Reads the buttons for the pause menu. In the menu: up and down (8, 4) move the cursor, A (0x800) chooses, B
 * (0x400) goes back to the race. On the help pages: B closes page 2, A closes page 3. */
void CRacePauseMenu_ExecPause(PauseMenu *self) {
    PadManager *pads;
    s32 newCursor;
    s32 move;
    if (self->state == 1) {
        s32 cursor = self->cursor;

        pads = g_padManager;
        move = 0;
        if (Pad_IsRepeat(pads, self->pad, 8)) {
            move = -1;
        }
        if (Pad_IsRepeat(pads, self->pad, 4)) {
            move++;
        }
        /* the entries form a ring */
        newCursor = (self->buttonCount + (cursor + move)) % self->buttonCount;
        if (Pad_IsTrig(pads, self->pad, 0x800)) {
            /* result 2 opens the help page, all others play the button animation and finish */
            if (sPauseMenuResults[self->pauseType][newCursor] == 2) {
                CRacePauseMenu_SetState(self, newCursor, 5);
            } else {
                CRacePauseMenu_SetState(self, newCursor, 3);
            }
        } else if (Pad_IsTrig(pads, self->pad, 0x400)) {
            /* result 0 = back to the race */
            self->result = 0;
            CRacePauseMenu_SetState(self, 0, 4);
        } else {
            CRacePauseMenu_SetState(self, newCursor, 2);
        }
    /* help page opened from the menu */
    } else if (self->state == 2) {
        if (Pad_IsTrig(g_padManager, self->pad, 0x400)) {
            CRacePauseMenu_SetState(self, 0, 6);
        }
    /* help page that was opened without the menu */
    } else if (self->state == 3) {
        if (Pad_IsTrig(g_padManager, self->pad, 0x800)) {
            CRacePauseMenu_SetState(self, 0, 8);
        }
    }
}
