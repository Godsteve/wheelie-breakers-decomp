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
