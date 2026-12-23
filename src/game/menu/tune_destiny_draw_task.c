/* game/menu/tune_destiny_draw_task.c  0x800DBE5C-0x800DBEA0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800DBE5C size 0x44 proven: writes RTTI vtable of CDestinyDrawTask */
typedef struct CDestinyDrawTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *destinyDraw;
} CDestinyDrawTask;

extern void *__vt__CDestinyDrawTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the Destiny Draw setting screen. The screen object itself is made later. */
CDestinyDrawTask *CDestinyDrawTask_ctor(CDestinyDrawTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CDestinyDrawTask;
    self->destinyDraw = NULL;
    return self;
}
