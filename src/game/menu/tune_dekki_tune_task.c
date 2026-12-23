/* game/menu/tune_dekki_tune_task.c  0x800D79CC-0x800D7A10. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800D79CC size 0x44 proven: writes RTTI vtable of CDekkiTuneTask */
typedef struct CDekkiTuneTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *menu;
} CDekkiTuneTask;

extern void *__vt__CDekkiTuneTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the deck tuning menu. The menu object itself is made later. */
CDekkiTuneTask *CDekkiTuneTask_ctor(CDekkiTuneTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CDekkiTuneTask;
    self->menu = NULL;
    return self;
}
