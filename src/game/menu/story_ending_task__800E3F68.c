/* game/menu/story_ending_task__800E3F68.c: CEndingTask_dtor. Belongs to game/menu/story_ending_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E3F68 size 0x88 proven: vtable slot +08 of RTTI class CEndingTask */
#include "wb/menu.h"

typedef struct CEndingTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ void *staffRoll;
} CEndingTask;

extern void *__vt__CEndingTask[];
void *CStaffRoll_dtor(void *self, s32 flag);
void *CLwTask_dtor(CLwTask *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the staff roll task: deletes the staff roll. flag > 0 also frees the object itself. */
CEndingTask *CEndingTask_dtor(CEndingTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = __vt__CEndingTask;
        if (self->staffRoll != NULL) {
            CStaffRoll_dtor(self->staffRoll, 1);
            self->staffRoll = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
