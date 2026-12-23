/* game/menu/story_gp_inter_task__800F232C.c: CGPInterTask_dtor. Belongs to game/menu/story_gp_inter_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F232C size 0x88 proven: vtable slot +08 of RTTI class CGPInterTask */
#include "wb/menu.h"

extern void *__vt__CGPInterTask[];

typedef struct CGPInterTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x8];
    /* 0x1C */ void *menu;
} CGPInterTask;

/* Destructor of the task for the Intermission menu between two Grand Prix races: deletes its menu, then the
 * CLwTask base. Frees the memory too if destroy is above 0. */
void *CGPInterTask_dtor(CGPInterTask *self, s32 destroy) {
    if (self != NULL) {
        self->vtable = __vt__CGPInterTask;
        if (self->menu != NULL) {
            CGPInterMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
