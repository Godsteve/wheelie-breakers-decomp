/* game/menu/story_gp_clear_task__800F374C.c: CGPClearTask_dtor. Belongs to game/menu/story_gp_clear_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F374C size 0x88 proven: vtable slot +08 of RTTI class CGPClearTask */
#include "wb/menu.h"

extern void *__vt__CGPClearTask[];

typedef struct CGPClearTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x8];
    /* 0x1C */ void *menu;
} CGPClearTask;

/* Destructor of the task for the picture shown when a cup is won: deletes its menu, then the CLwTask base.
 * Frees the memory too if destroy is above 0. */
void *CGPClearTask_dtor(CGPClearTask *self, s32 destroy) {
    if (self != NULL) {
        self->vtable = __vt__CGPClearTask;
        if (self->menu != NULL) {
            CGPClearMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
