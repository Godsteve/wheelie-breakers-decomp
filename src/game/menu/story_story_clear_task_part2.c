/* game/menu/story_story_clear_task_part2.c  0x800FD250-0x800FD29C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800FD250 size 0x4C proven: writes RTTI vtable of CStoryClearTask */
void *CLwTask_ctor(void *self, s32 priority);
extern void *__vt__CStoryClearTask[];

typedef struct CStoryClearTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ s32 child;
    /* 0x18 */ u8 unk18_[0x4];
    /* 0x1C */ s32 menu;
    /* 0x20 */ s32 menuCommon;
} CStoryClearTask;

/* Constructor of the task for the ending picture with Yusei after Story Mode. Sets up the CLwTask base and
 * clears the pointers to the menu, the common menu data and the child task. The menu itself is made later by
 * the Init function. priority is passed on to CLwTask. */
void *CStoryClearTask_ctor(CStoryClearTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->menu = 0;
    self->vtable = __vt__CStoryClearTask;
    self->menuCommon = 0;
    self->child = 0;
    return self;
}
