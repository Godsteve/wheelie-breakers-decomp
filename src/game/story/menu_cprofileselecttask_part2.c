/* game/story/menu_cprofileselecttask_part2.c  0x800A7728-0x800A77EC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 CProfileSelectTask_Draw(void *arg0);
void ProfileSelectCtrl_Draw(void *arg0);

/* 800A7728 size 0x3C proven: RTTI class CProfileSelectTask, vtable 8026A238; slot 68 */
s32 CProfileSelectTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        ProfileSelectCtrl_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}

/* 800A7764 size 0x88 proven: RTTI class CProfileSelectTask, vtable 8026A238; slot 70, states 7/8 */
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
/* Called while the task that follows runs. When it has ended it is deleted and this task asks to run again. */
extern "C" s32 CProfileSelectTask_WaitChild(LwTask *self) {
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
