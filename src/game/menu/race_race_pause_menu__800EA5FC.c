/* game/menu/race_race_pause_menu__800EA5FC.c: CRacePauseMenu_ExecResult. Belongs to game/menu/race_race_pause_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800EA5FC size 0x11C tested: up/down/A input, items lbl_8026FBE0 | live: with menu type 1 (Replay, Race Again, Change Rules, Exit) it runs instead of ExecPause; off: down key does nothing, on: cursor moves */
#include "wb/menu.h"

typedef struct PauseMenu {
    /* 0x0 */ u8 unk0_[0xD4];
    /* 0xD4 */ s32 retryType;
    /* 0xD8 */ u8 unkD8_[0x8];
    /* 0xE0 */ s32 state;
    /* 0xE4 */ s32 cursor;
    /* 0xE8 */ s32 buttonCount;
    /* 0xEC */ u8 unkEC_[0x11C];
    /* 0x208 */ s32 pad;
} PauseMenu;

extern s32 sRetryMenuResults[][4];
typedef struct PadManager PadManager;
extern PadManager *g_padManager;
s32 Pad_IsRepeat(PadManager *self, s32 pad, s32 button);
s32 Pad_IsTrig(PadManager *self, s32 pad, s32 button);
void CRacePauseMenu_SetState(PauseMenu *self, s32 cursor, s32 state);

/* Reads the buttons for the menu after a race: up and down (8, 4) move the cursor, A (0x800) chooses. There is
 * no way back with B. */
void CRacePauseMenu_ExecResult(PauseMenu *self) {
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
            /* result 2 has its own decide sound (action 9) */
            if (sRetryMenuResults[self->retryType][newCursor] == 2) {
                CRacePauseMenu_SetState(self, newCursor, 9);
            } else {
                CRacePauseMenu_SetState(self, newCursor, 3);
            }
        } else {
            CRacePauseMenu_SetState(self, newCursor, 2);
        }
    }
}
