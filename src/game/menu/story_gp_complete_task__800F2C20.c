/* game/menu/story_gp_complete_task__800F2C20.c: CGPCompleteTask_dtor. Belongs to game/menu/story_gp_complete_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F2C20 size 0x88 proven: vtable slot +08 of RTTI class CGPCompleteTask */
#include "wb/menu.h"

extern void *__vt__CGPCompleteTask[];

typedef struct CGPCompleteTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x8];
    /* 0x1C */ void *menu;
} CGPCompleteTask;

/* Destructor of the task for the picture shown after the last cup: deletes its menu, then the CLwTask base.
 * Frees the memory too if destroy is above 0. */
void *CGPCompleteTask_dtor(CGPCompleteTask *self, s32 destroy) {
    if (self != NULL) {
        self->vtable = __vt__CGPCompleteTask;
        if (self->menu != NULL) {
            CGPCompleteMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
