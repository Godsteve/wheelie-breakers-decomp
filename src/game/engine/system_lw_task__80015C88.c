/* game/engine/system_lw_task__80015C88.c: TaskManager_DeleteDead. Belongs to game/engine/system_lw_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80015C88 size 0x198 proven: deletes tasks in the dead states */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
class Task {
public:
    /* 0x00 */ s32 state; /* 0 new, 1 init, 2 loading, 3 start, 4 sleep, 5 wake, 6 running, 7 and 8 end, 9 killed, 10 dead, 11-16 requests */
    /* 0x04 */ s32 priority;
    /* 0x08 */ Task *next;
    /* 0x0C */ Task *prev;
    virtual ~Task();
    virtual s32 GetState();
    virtual void RequestRun();
    virtual void RequestEnd7();
    virtual void RequestEnd8();
    virtual void FinishLoading();
    virtual void Sleep();
    virtual void Wake();
    virtual void Kill();
    virtual s32 IsDead();
    virtual void OnInit();
    virtual void OnLoadWait();
    virtual void OnStart();
    virtual void OnSleep();
    virtual void OnWake();
    virtual void OnUpdate();
    virtual void OnUpdateMode1();
    virtual void OnUpdateMode2();
    virtual void OnDraw();
    virtual void OnDrawMode1();
    virtual void OnDrawMode2();
    virtual void OnDrawLate();
    virtual void OnDrawLateMode1();
    virtual void OnDrawLateMode2();
    virtual void OnPostUpdate();
    virtual void OnSlot6C();
    virtual void OnEnd();
};
struct TaskLists {
    /* 0x00 */ Task *heads[4];
    /* 0x10 */ Task *tails[4];
};
/* killed tasks (9) wait one frame as dead (10) before they are deleted; the recursion was built in three times */
extern "C" void TaskManager_DeleteDeadList(TaskLists *self, Task *task);

static inline void TaskManager_DeleteDeadList1(TaskLists *self, Task *task) {
    Task *next = task->next;

    switch (task->state) {
    case 9:
        task->state = 10;
        break;
    case 10:
        if (task != NULL) {
            delete task;
        }
        break;
    }
    if (next != NULL) {
        TaskManager_DeleteDeadList(self, next);
    }
}
static inline void TaskManager_DeleteDeadList2(TaskLists *self, Task *task) {
    Task *next = task->next;

    switch (task->state) {
    case 9:
        task->state = 10;
        break;
    case 10:
        if (task != NULL) {
            delete task;
        }
        break;
    }
    if (next != NULL) {
        TaskManager_DeleteDeadList1(self, next);
    }
}
static inline void TaskManager_DeleteDeadList3(TaskLists *self, Task *task) {
    Task *next = task->next;

    switch (task->state) {
    case 9:
        task->state = 10;
        break;
    case 10:
        if (task != NULL) {
            delete task;
        }
        break;
    }
    if (next != NULL) {
        TaskManager_DeleteDeadList2(self, next);
    }
}
/* Deletes the tasks that have ended. A killed task (state 9) first becomes state 10 and is deleted one frame
 * later. The first task of each list is handled here, the rest by a helper that calls itself. */
extern "C" void TaskManager_DeleteDead(TaskLists *self) {
    for (s32 i = 0; i < 4; i++) {
        Task *task = self->heads[i];

        if (task != NULL) {
            /* Read the next task first, because this one may be deleted. */
            Task *next = task->next;

            switch (task->state) {
            case 9:
                task->state = 10;
                break;
            case 10:
                if (task != NULL) {
                    delete task;
                }
                break;
            }
            if (next != NULL) {
                TaskManager_DeleteDeadList3(self, next);
            }
        }
    }
}
#pragma cplusplus reset
