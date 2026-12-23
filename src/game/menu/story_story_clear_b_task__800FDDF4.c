/* game/menu/story_story_clear_b_task__800FDDF4.c: CStoryClearBTask_dtor. Belongs to game/menu/story_story_clear_b_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800FDDF4 size 0x88 proven: vtable slot +08 of RTTI class CStoryClearBTask */
#include "wb/menu.h"

extern void *__vt__CStoryClearBTask[];

typedef struct CStoryClearBTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x8];
    /* 0x1C */ void *menu;
} CStoryClearBTask;

/* Destructor of the task for the ending picture with Jack after Story Mode: deletes its menu, then the CLwTask
 * base. Frees the memory too if destroy is above 0. */
void *CStoryClearBTask_dtor(CStoryClearBTask *self, s32 destroy) {
    if (self != NULL) {
        self->vtable = __vt__CStoryClearBTask;
        if (self->menu != NULL) {
            CStoryClearBMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
