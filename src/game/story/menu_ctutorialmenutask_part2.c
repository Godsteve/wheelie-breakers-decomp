/* game/story/menu_ctutorialmenutask_part2.c  0x800BF95C-0x800BFA20. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 CTutorialMenuTask_Draw(CTutorialMenuTask *self);
void TutorialMenuCtrl_Draw(void *arg0);

/* 800BF95C size 0x3C proven: RTTI class CTutorialMenuTask, vtable 8026E340; slot 68 */
s32 CTutorialMenuTask_Draw(CTutorialMenuTask *self) {
    s32 temp_r0;

    temp_r0 = self->base.step;
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        TutorialMenuCtrl_Draw(self->ctrl);
    }
    return 0;
}

/* 800BF998 size 0x88 proven: RTTI class CTutorialMenuTask, vtable 8026E340; slot 70, states 7/8 */
#pragma cplusplus on
#ifndef LWTASK_CLASS
#define LWTASK_CLASS
class LwTask {
public:
    s32 state;    /* 0x00 */
    s32 priority; /* 0x04 */
    LwTask *next; /* 0x08 */
    LwTask *prev; /* 0x0C */
    virtual ~LwTask();            /* 0x08 */
    virtual s32 getState();       /* 0x0C */
    virtual void requestRun();    /* 0x10 */
    virtual void requestState7(); /* 0x14 */
    virtual void requestState8(); /* 0x18 */
    virtual void finishLoading(); /* 0x1C */
    virtual void sleep();         /* 0x20 */
    virtual void wake();          /* 0x24 */
    virtual void kill();          /* 0x28 */
    virtual s32 isDead();         /* 0x2C */
    LwTask *child; /* 0x14: task that is waited for */
    s32 step;      /* 0x18 */
};
#endif
/* Runs while another screen is open on top of the tutorial menu. When that child task is dead it is deleted and
 * the task goes on running. */
extern "C" s32 CTutorialMenuTask_WaitChild(LwTask *self) {
    if (self->child->isDead()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        self->requestRun();
    }
    return 0;
}
#pragma cplusplus reset
