/* game/menu/tune_keybord_dwhell_task_part3.c  0x8011818C-0x80118278. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CKeybordDwhellMenu_GetResult(void *arg0);
void *CKeybordDwhellMenu_dtor(void *self, s32 mode);
MenuTask *CKeybordDwhellTask_dtor(MenuTask *self, s32 mode);
void *CLwTask_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *__vt__CKeybordDwhellTask[];

/* 8011818C size 0x8 likely: returns result member | live: ran only where expected */
s32 CKeybordDwhellMenu_GetResult(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x10);
}

/* 80118194 size 0x5C proven: writes RTTI vtable of CKeybordDwhellTask */
extern void *__vt__CKeybordDwhellTask[];

typedef struct CKeybordDwhellTask {
    MenuTask task;
    u8 fromStory;
} CKeybordDwhellTask;

/* Sets up the Duel Runner name task with an empty menu and no child task. fromStory is set when the screen is
 * one step of making a new profile; it decides which screen comes next. */
CKeybordDwhellTask *CKeybordDwhellTask_ctor(CKeybordDwhellTask *self, s32 priority, u8 fromStory) {
    CLwTask_ctor(&self->task.base, priority);
    self->task.base.vtable = __vt__CKeybordDwhellTask;
    self->fromStory = fromStory;
    self->task.menu = NULL;
    self->task.menuCommon = NULL;
    self->task.child = NULL;
    return self;
}

/* 801181F0 size 0x88 proven: vtable slot +08 of RTTI class CKeybordDwhellTask */
/* Frees the Duel Runner name task and its menu. The task itself is freed only when mode is above 0. */
MenuTask *CKeybordDwhellTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CKeybordDwhellTask;
        if (self->menu != NULL) {
            CKeybordDwhellMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
