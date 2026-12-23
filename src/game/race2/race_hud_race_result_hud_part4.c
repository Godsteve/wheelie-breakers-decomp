/* game/race2/race_hud_race_result_hud_part4.c  0x8008F204-0x8008F310. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 Pad_IsRepeatAny(void *self, u32 buttons);
s32 Pad_IsTrigAny(void *self, u32 buttons);
void RaceResultHud_SetMenuState(RaceResultHud *self, s32 cursor, s32 state);
void RaceResultHud_UpdateMenu(RaceResultHud *self);
extern void *g_padManager;
extern s32 lbl_80269000[][4];

/* 8008F204 size 0x10C proven: button cursor and decide */
/* Lets the player move through the buttons of the result screen and choose one. The input of all pads counts. */
void RaceResultHud_UpdateMenu(RaceResultHud *self) {
    void *padManager = g_padManager;
    s32 move;
    s32 cursor = self->cursor;

    move = 0;
    /* Pad bits: 8 up, 4 down, 0x800 A. */
    if (Pad_IsRepeatAny(padManager, 8) != 0) {
        move--;
    }
    if (Pad_IsRepeatAny(padManager, 4) != 0) {
        move++;
    }
    /* Going past the first or last button comes out at the other end. */
    cursor = (self->buttonCount + (cursor + move)) % self->buttonCount;
    if (Pad_IsTrigAny(padManager, 0x800) != 0) {
        /* Buttons of kind 2 (race again) use menu state 6, all others 5. Only the sound differs; both are chosen. */
        if (lbl_80269000[self->mode][cursor] == 2) {
            RaceResultHud_SetMenuState(self, cursor, 6);
        } else {
            RaceResultHud_SetMenuState(self, cursor, 5);
        }
        self->nextState = 14;
    } else {
        RaceResultHud_SetMenuState(self, cursor, 4);
    }
}
