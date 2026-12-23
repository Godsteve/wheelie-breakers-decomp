/* game/story/menu_cstorytask_part2.c  0x800B98CC-0x800B9990. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 CStoryTask_Draw(CStoryTask *self);
void StoryCtrl_Draw(void *arg0);

/* 800B98CC size 0x3C proven: RTTI class CStoryTask, vtable 8026C8D0; slot 68 */
s32 CStoryTask_Draw(CStoryTask *self) {
    s32 temp_r0;

    temp_r0 = self->base.step;
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        StoryCtrl_Draw(self->ctrl);
    }
    return 0;
}

/* 800B9908 size 0x88 proven: RTTI class CStoryTask, vtable 8026C8D0; slot 70, states 7/8 */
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
/* Runs while another screen is open on top of the story menu. When that child task is dead it is deleted and
 * the task goes on running. */
extern "C" s32 CStoryTask_WaitChild(LwTask *self) {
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
