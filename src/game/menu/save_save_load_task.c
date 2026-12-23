/* game/menu/save_save_load_task.c  0x80119F14-0x8011A010. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CLwTask_ctor(CLwTask *self, s32 arg1);
void *CLwTask_dtor(void *arg0, s32 arg1);
u8 CSaveLoadTask_GetResult(CSaveLoadTask *self);
s32 CSaveLoadTask_Init(CSaveLoadTask *self);
void CSaveLoadTask_SetMode(CSaveLoadTask *self, s32 arg1);
CSaveLoadTask *CSaveLoadTask_ctor(CSaveLoadTask *self, s32 priority);
s32 CSaveLoadTask_dtor(CSaveLoadTask *self, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *__vt__CSaveLoadTask[];

/* 80119F14 size 0x44 proven: writes RTTI vtable of CSaveLoadTask */
/* Sets up the save and load task. Mode 0 (save) is the default; CSaveLoadTask_SetMode changes it. */
CSaveLoadTask *CSaveLoadTask_ctor(CSaveLoadTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CSaveLoadTask;
    self->mode = 0;
    return self;
}

/* 80119F58 size 0x58 proven: vtable slot +08 of RTTI class CSaveLoadTask */
s32 CSaveLoadTask_dtor(CSaveLoadTask *self, s32 arg1) {
    if (self != NULL) {
        CLwTask_dtor(self, 0);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}

/* 80119FB0 size 0x8 proven: +1c mode: 0 save when dirty, 1 save, 2 load, 3 create, 4 error */
void CSaveLoadTask_SetMode(CSaveLoadTask *self, s32 arg1) {
    self->mode = arg1;
}

/* 80119FB8 size 0x8 proven: byte +19 */
u8 CSaveLoadTask_GetResult(CSaveLoadTask *self) {
    return self->result;
}

/* 80119FC0 size 0x20 proven: vtable slot +30 of RTTI class CSaveLoadTask */
s32 CSaveLoadTask_Init(CSaveLoadTask *self) {
    self->done = 0;
    self->result = 0;
    self->unk20_[0] = 0;
    self->unk28 = 0;
    self->step = 0;
    return 0;
}

/* 80119FE0 size 0x30 proven: vtable slot +34 of RTTI class CSaveLoadTask */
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

/* Loading step of the save and load task. There is nothing to wait for here, so the task goes on to its Exec
 * step at once. */
extern "C" s32 CSaveLoadTask_WaitLoad(LwTask *self) {
    self->start();
    return 0;
}
#pragma cplusplus reset
