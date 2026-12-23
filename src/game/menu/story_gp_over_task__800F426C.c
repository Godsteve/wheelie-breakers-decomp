/* game/menu/story_gp_over_task__800F426C.c: CGPOverMenu_ExecInput. Belongs to game/menu/story_gp_over_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F426C size 0x13C tested: pad input to the view | live: off (returns 1): OK does nothing, the screen stays; called from Exec only */
#include "wb/menu.h"

typedef struct PadManager PadManager;
typedef struct GPOverMenu {
    /* 0x0 */ void *menuCommon;
    /* 0x4 */ void *view;
    /* 0x8 */ s32 state;
    /* 0xC */ s32 unkC;
    /* 0x10 */ s32 result; /* cursor returned by the view */
    /* 0x14 */ u8 unk14;
    /* 0x18 */ const char *title;
    /* 0x1C */ u8 visible;
    /* 0x20 */ s32 layoutType;
} GPOverMenu;

s32 CGPOverView_GetCursor(void *view, s32 button);
void CGPOverView_Update(void *view);
s32 Pad_IsRepeat(PadManager *pads, s32 pad, s32 button);
s32 Pad_IsTrig(PadManager *pads, s32 pad, s32 button);
extern void *gGameData;
extern PadManager *g_padManager;

/* Reads the buttons of the main controller for this menu and updates the view. Returns 0 when button 0x800 (A)
 * closes the menu, otherwise 1. The view has no lines to choose: its GetCursor function always gives 0. */
s32 CGPOverMenu_ExecInput(GPOverMenu *self) {
    const s32 pad = M2C_FIELD(gGameData, s32 *, 0x7B38);
    PadManager *const pads = g_padManager;
    s32 running = 1;

    /* direction bits: 8 up, 4 down, 1 left, 2 right; the held button repeats */
    if (Pad_IsRepeat(pads, pad, 8)) {
        self->result = CGPOverView_GetCursor(self->view, 8);
    } else if (Pad_IsRepeat(pads, pad, 4)) {
        self->result = CGPOverView_GetCursor(self->view, 4);
    } else if (Pad_IsRepeat(pads, pad, 1)) {
        self->result = CGPOverView_GetCursor(self->view, 1);
    } else if (Pad_IsRepeat(pads, pad, 2)) {
        self->result = CGPOverView_GetCursor(self->view, 2);
    /* A ends the menu */
    } else if (Pad_IsTrig(pads, pad, 0x800)) {
        running = 0;
    } else {
        /* B is read, but nothing is done with it */
        Pad_IsTrig(pads, pad, 0x400);
    }
    CGPOverView_Update(self->view);
    return running;
}
