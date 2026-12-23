/* game/menu/tune_player_edit_task_part3.c  0x801151B0-0x80115294. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CLwTask_dtor(void *arg0, s32 arg1);
void *CPlayerEditMenu_dtor(void *self, s32 mode);
MenuTask *CPlayerEditTask_dtor(MenuTask *self, s32 mode);
void __dl__FPv(s32 arg0);
extern void *__vt__CPlayerEditTask[];

/* 801151B0 size 0x5C proven: writes RTTI vtable of CPlayerEditTask */
extern void *__vt__CPlayerEditTask[];

typedef struct CPlayerEditTask {
    MenuTask task;
    u8 fromStory;
} CPlayerEditTask;

/* Constructor of the "Character Design" task. fromStory tells that the screen is part of a chain of screens
 * (player name, character, Duel Runner), so another screen follows. priority is passed on to CLwTask. */
CPlayerEditTask *CPlayerEditTask_ctor(CPlayerEditTask *self, s32 priority, u8 fromStory) {
    CLwTask_ctor(&self->task.base, priority);
    self->task.base.vtable = __vt__CPlayerEditTask;
    self->fromStory = fromStory;
    self->task.menu = NULL;
    self->task.menuCommon = NULL;
    self->task.child = NULL;
    return self;
}

/* 8011520C size 0x88 proven: vtable slot +08 of RTTI class CPlayerEditTask */
/* Destructor of the "Character Design" task: deletes its menu, then the CLwTask base. Frees the memory too if
 * mode is above 0. */
MenuTask *CPlayerEditTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CPlayerEditTask;
        if (self->menu != NULL) {
            CPlayerEditMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
