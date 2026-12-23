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
extern s32 COptionTask_vtable[];
void OptionCtrl_dtor(void *self, s32 flag);
void *CLwTask_dtor(void *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the options task. Frees the controller and a child task if there is one; the memory of the task
 * is freed only when flag is above 0. */
MenuTaskBase *COptionTask_dtor(MenuTaskBase *self, s32 flag) {
    if (self != NULL) {
        ((CLwTask *)self)->vtable = COptionTask_vtable;
        if (self->ctrl != NULL) {
            OptionCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}
#pragma cplusplus reset
