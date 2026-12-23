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
extern "C" {
void *operator_new(u32 size, s32 heap);
LwTask *CStoryNextTask_ctor(LwTask *self, s32 priority);

/* Runs while the screen with the unlocked things is open. When it is dead it is deleted, the task for the next
 * stage is created and this task ends. */
s32 CStoryScriptTask_WaitChild(LwTask *self) {
    LwTask *next;

    if (self->child->isDead()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        next = (LwTask *)operator_new(0x24, 0);
        if (next != NULL) {
            next = CStoryNextTask_ctor(next, 2);
        }
        self->child = next;
        self->kill();
    }
    return 0;
}
}
#pragma cplusplus reset
