/* game/menu/story_ending_task.c  0x800E3F24-0x800E3F68. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800E3F24 size 0x44 proven: writes RTTI vtable of CEndingTask */
typedef struct CEndingTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ void *staffRoll;
} CEndingTask;

extern void *__vt__CEndingTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the staff roll. The staff roll itself is made later. */
CEndingTask *CEndingTask_ctor(CEndingTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CEndingTask;
    self->staffRoll = NULL;
    return self;
}
