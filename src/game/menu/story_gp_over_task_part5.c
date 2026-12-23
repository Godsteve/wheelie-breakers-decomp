/* game/menu/story_gp_over_task_part5.c  0x800F474C-0x800F4818. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CGPOverMenu_Draw(void *arg0);
s32 CGPOverTask_Draw(void *arg0);
s32 CGPOverView_ctor(void *arg0, s32 arg1);

/* 800F474C size 0x3C proven: vtable slot +68 of RTTI class CGPOverTask */
s32 CGPOverTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CGPOverMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}

/* 800F4788 size 0x88 proven: vtable slot +70 of RTTI class CGPOverTask */
#pragma cplusplus on
class TaskBase {
public:
    s32 state_;         /* 0x0 */
    s32 priority;       /* 0x4 */
    TaskBase *next;       /* 0x8 */
    TaskBase *prev;       /* 0xC */
    virtual ~TaskBase();  /* vtable at 0x10 */
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual s32 f2C();  /* true when the task is finished */
};

class ScreenTask : public TaskBase {
public:
    TaskBase *child;      /* 0x14 */
};

/* Runs while the task waits for a child task: when the child has ended, deletes it and lets this task run
 * again. Always returns 0. */
extern "C" s32 CGPOverTask_ExecChild(ScreenTask *self) {
    /* slot 2C: has the child ended? */
    if (self->child->f2C()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        /* slot 10: run again */
        self->f10();
    }
    return 0;
}
#pragma cplusplus reset

/* 800F4810 size 0x8 likely: clears members | live: ran only where expected */
s32 CGPOverView_ctor(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x60) = arg1;
    return (s32) arg0;
}
