/* game/menu/story_gp_inter_task_part4.c  0x800F2190-0x800F232C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800F2190 size 0x150 proven: up/down over 3 entries, returns cursor */
extern void *gMenuData;
void Anm_Restart(void *self);
void *Anm_GetObj(void *self);
void Model_SetAnim(void *model, void *anmObj);
void MenuData_SetHelpText(void *self, const char *text);

typedef struct InterView {
    /* 0x0 */ CTextPaneSet *paneSets;
    /* 0x4 */ void *models[13];
    /* 0x38 */ void *posModels[13];
    /* 0x6C */ void *anms[6];  /* selected, not selected */
    /* 0x84 */ u8 unk84_[0xAC];
    /* 0x130 */ s32 isIdle[3];
    /* 0x13C */ s32 cursor;
    /* 0x140 */ s32 visible;
    /* 0x144 */ u8 unk144_[0xC0];
    /* 0x204 */ const char *text[6];  /* [0..2] names, [3..5] help texts */
} InterView;

/* Moves the cursor of the Intermission menu one line (button 8 = up, 4 = down) and returns the new line. Wraps
 * around the three lines. Any other button leaves the cursor and only sets the help text again. */
s32 CGPInterView_MoveCursor(InterView *self, s32 button) {
    s32 previous = self->cursor;
    s32 cursor;

    switch (button) {
    case 8:
        self->cursor--;
        break;
    case 4:
        self->cursor++;
        break;
    }
    /* wrap around, three lines */
    if (self->cursor > 2) {
        self->cursor %= 3;
    } else if (self->cursor < 0) {
        self->cursor += 3;
    }
    /* old line: play its "cursor leaves" animation */
    if (previous != self->cursor) {
        self->isIdle[previous] = 1;
        Anm_Restart(self->anms[previous * 2 + 1]);
        Model_SetAnim(self->models[previous], Anm_GetObj(self->anms[previous * 2 + 1]));
        /* new line: play its "cursor comes" animation */
        cursor = self->cursor;
        self->isIdle[cursor] = 0;
        Anm_Restart(self->anms[cursor * 2]);
        Model_SetAnim(self->models[cursor], Anm_GetObj(self->anms[cursor * 2]));
    }
    /* texts 3-5 are the help texts of the lines */
    MenuData_SetHelpText(gMenuData, self->text[self->cursor + 3]);
    return self->cursor;
}

/* 800F22E0 size 0x4C proven: writes RTTI vtable of CGPInterTask */
void *CLwTask_ctor(void *self, s32 priority);
extern void *__vt__CGPInterTask[];

typedef struct CGPInterTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ s32 child;
    /* 0x18 */ u8 unk18_[0x4];
    /* 0x1C */ s32 menu;
    /* 0x20 */ s32 menuCommon;
} CGPInterTask;

/* Constructor of the task for the Intermission menu between two Grand Prix races. Sets up the CLwTask base and
 * clears the pointers to the menu, the common menu data and the child task. The menu itself is made later by
 * the Init function. priority is passed on to CLwTask. */
void *CGPInterTask_ctor(CGPInterTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->menu = 0;
    self->vtable = __vt__CGPInterTask;
    self->menuCommon = 0;
    self->child = 0;
    return self;
}
