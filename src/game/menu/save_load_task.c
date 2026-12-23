/* game/menu/save_load_task.c  0x80119CAC-0x80119D78. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CLoadTask_Init(void);
CLwTask *CLoadTask_ctor(CLwTask *self, s32 priority);
s32 CLoadTask_dtor(s32 arg0, s32 arg1);
CLwTask *CLwTask_ctor(CLwTask *self, s32 priority);
void *CLwTask_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *__vt__CLoadTask[];

/* 80119CAC size 0x3C proven: writes RTTI vtable of CLoadTask */
/* Sets up the task that loads the save file at the start of the game. */
CLwTask *CLoadTask_ctor(CLwTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->vtable = __vt__CLoadTask;
    return self;
}

/* 80119CE8 size 0x58 proven: vtable slot +08 of RTTI class CLoadTask */
s32 CLoadTask_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CLwTask_dtor((void *) arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 80119D40 size 0x8 proven: vtable slot +30 of RTTI class CLoadTask */
s32 CLoadTask_Init(void) {
    return 0;
}

/* 80119D48 size 0x30 proven: vtable slot +34 of RTTI class CLoadTask */
#pragma cplusplus on
/* CLwTask with its real virtual table; f0C.. are named by slot offset where the role is not known */
class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();             /* 0x08 */
    virtual void f0C();
    virtual void resume();         /* 0x10 */
    virtual void f14();
    virtual void f18();
    virtual void start();          /* 0x1C: loading is done, run */
    virtual void f20();
    virtual void f24();
    virtual void end();            /* 0x28 */
    virtual s32 isEnded();         /* 0x2C */
    virtual s32 init();            /* 0x30 */
    virtual s32 waitLoad();        /* 0x34 */
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual s32 exec();            /* 0x44 */
};

/* Loading step of the start-up load task. There is nothing to wait for here, so the task goes on to its Exec
 * step at once. */
extern "C" s32 CLoadTask_WaitLoad(LwTask *self) {
    self->start();
    return 0;
}
#pragma cplusplus reset
