/* game/menu/system_init_task__800EAED4.c: CInitTask_WaitLoad. Belongs to game/menu/system_init_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800EAED4 size 0xD8 proven: vtable slot +34 of RTTI class CInitTask */
#include "wb/menu.h"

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
};

extern "C" {
void *operator_new(u32 size, s32 heap);
extern void *gTextData;
s32 TextData_IsReady(void *self);
extern void *gCardInfo;
extern void *gFileDeleteTask;
s32 CardInfo_Update(void *self);
void CFileDeleteTask_Create(void *self);
void *CNowLoadingTask_ctor(void *self, s32 priority);
void *CStrapMenuTask_ctor(void *self, s32 priority);
u32 OSGetTick(void);
void srand(u32 seed);
}

/* Loading step of the start-up task. When texts and card data are loaded, it creates the file delete task, the
 * loading picture task and the task for the strap screen, starts the random numbers from the clock and ends
 * itself. */
extern "C" s32 CInitTask_WaitLoad(ScreenTask *self) {
    s32 loading = 0;

    if (!TextData_IsReady(gTextData)) {
        loading = 1;
    }
    if (CardInfo_Update(gCardInfo)) {
        loading = 1;
    }
    if (!loading) {
        void *task;

        /* call f1C: go to the running step */
        self->f1C();
        CFileDeleteTask_Create(gFileDeleteTask);
        task = operator_new(0x5C, 0);
        if (task != NULL) {
            /* the new tasks register themselves, so no pointer is kept here */
            CNowLoadingTask_ctor(task, 2);
        }
        task = operator_new(0x24, 0);
        if (task != NULL) {
            CStrapMenuTask_ctor(task, 2);
        }
        /* random numbers; then end this task (call f28) */
        srand(OSGetTick());
        self->f28();
    }
    return 0;
}
#pragma cplusplus reset
