/* game/menu/tune_dwhell_tune_task__800DCE6C.c: CDwhellTuneTask_dtor. Belongs to game/menu/tune_dwhell_tune_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800DCE6C size 0x88 proven: vtable slot +08 of RTTI class CDwhellTuneTask */
#include "wb/menu.h"

typedef struct CDwhellTuneTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *menu;
} CDwhellTuneTask;

extern void *__vt__CDwhellTuneTask[];
void *CDwhellTuneMenu_dtor(void *self, s32 flag);
void *CLwTask_dtor(CLwTask *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the Duel Runner tuning task: deletes the menu. flag > 0 also frees the object itself. */
CDwhellTuneTask *CDwhellTuneTask_dtor(CDwhellTuneTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = __vt__CDwhellTuneTask;
        if (self->menu != NULL) {
            CDwhellTuneMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
