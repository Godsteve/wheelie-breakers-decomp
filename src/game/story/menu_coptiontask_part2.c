/* game/story/menu_coptiontask_part2.c  0x800AD0CC-0x800AD20C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 COptionTask_Draw(void *arg0);
void OptionCtrl_Draw(OptionCtrl *self);

/* 800AD0CC size 0x3C proven: RTTI class COptionTask, vtable 8026AE88; slot 68 */
s32 COptionTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        OptionCtrl_Draw(M2C_FIELD(arg0, OptionCtrl **, 0x1C));
    }
    return 0;
}

/* 800AD108 size 0x104 proven: RTTI class COptionTask, vtable 8026AE88; slot 70, states 7/8 */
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
#ifndef MENUTASK_CLASS
#define MENUTASK_CLASS
class MenuTaskBase : public LwTask {
public:
    void *ctrl;     /* 0x1C */
    void *menuBase; /* 0x20 */
};
#endif
extern "C" {
s32 OptionCtrl_GetPage(void *self);
void OptionCtrl_UpdateNewMarks(void *self);
void OptionCtrl_ShowEditHelp(void *self);
void OptionCtrl_RefreshTop(void *self);

/* Runs while a screen that was opened from the options is active. When it is dead it is deleted; then the
 * options go on, or end as well when step is 2. */
s32 COptionTask_WaitChild(MenuTaskBase *self) {
    if (self->child->isDead()) {
        /* The options are to close too. */
        if (self->step == 2) {
            self->kill();
            if (self->child != NULL) {
                delete self->child;
                self->child = NULL;
            }
        } else {
            if (self->child != NULL) {
                delete self->child;
                self->child = NULL;
            }
            /* Go on, and show what may have changed in the other screen. */
            self->requestRun();
            if (OptionCtrl_GetPage(self->ctrl) == 2) {
                OptionCtrl_UpdateNewMarks(self->ctrl);
                OptionCtrl_ShowEditHelp(self->ctrl);
            } else {
                OptionCtrl_RefreshTop(self->ctrl);
            }
        }
    }
    return 0;
}
}
#pragma cplusplus reset
