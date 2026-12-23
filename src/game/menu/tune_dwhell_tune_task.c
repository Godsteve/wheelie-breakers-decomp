/* game/menu/tune_dwhell_tune_task.c  0x800DCE28-0x800DCE6C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800DCE28 size 0x44 proven: writes RTTI vtable of CDwhellTuneTask */
typedef struct CDwhellTuneTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *menu;
} CDwhellTuneTask;

extern void *__vt__CDwhellTuneTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the Duel Runner tuning menu. The menu object itself is made later. */
CDwhellTuneTask *CDwhellTuneTask_ctor(CDwhellTuneTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CDwhellTuneTask;
    self->menu = NULL;
    return self;
}
