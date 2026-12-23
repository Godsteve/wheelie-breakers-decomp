/* game/menu/story_prologue_task__800D4E18.c: CPrologueTask_dtor. Belongs to game/menu/story_prologue_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800D4E18 size 0x88 proven: vtable slot +08 of RTTI class CPrologueTask */
#include "wb/menu.h"

typedef struct CPrologueTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *prologue;
} CPrologueTask;

extern void *__vt__CPrologueTask[];
void CPrologue_dtor(void *self, s32 flag);
void *CLwTask_dtor(CLwTask *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the prologue task: deletes the prologue. flag > 0 also frees the object itself. */
CPrologueTask *CPrologueTask_dtor(CPrologueTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = __vt__CPrologueTask;
        if (self->prologue != NULL) {
            CPrologue_dtor(self->prologue, 1);
            self->prologue = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
