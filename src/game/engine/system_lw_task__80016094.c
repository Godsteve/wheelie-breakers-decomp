/* game/engine/system_lw_task__80016094.c: TaskManager_DeleteDeadList. Belongs to game/engine/system_lw_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80016094 size 0x198 proven: recursive helper of DeleteDead */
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

/* Goes through a list and deletes the ended tasks: state 9 becomes 10, and state 10 is deleted. */
extern "C" void TaskManager_DeleteDeadList(TaskLists *self, Task *task) {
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
#pragma cplusplus reset
