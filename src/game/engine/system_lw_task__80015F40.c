/* game/engine/system_lw_task__80015F40.c: TaskManager_CallSlot6CList. Belongs to game/engine/system_lw_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80015F40 size 0x14C likely: recursive helper of CallSlot6C | live: ran only where expected */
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
/* the compiler built the recursion into itself three times */
extern "C" void TaskManager_CallSlot6CList(TaskLists *self, Task *task);

static inline void Task_CallSlot6C(Task *task) {
    switch (task->state) {
    case 0:
        break;
    case 6:
    case 8:
    case 16:
        task->OnSlot6C();
        break;
    }
}

static inline void TaskManager_CallSlot6CList1(TaskLists *self, Task *task) {
    Task_CallSlot6C(task);
    if (task->next != NULL) {
        TaskManager_CallSlot6CList(self, task->next);
    }
}

static inline void TaskManager_CallSlot6CList2(TaskLists *self, Task *task) {
    Task_CallSlot6C(task);
    if (task->next != NULL) {
        TaskManager_CallSlot6CList1(self, task->next);
    }
}

static inline void TaskManager_CallSlot6CList3(TaskLists *self, Task *task) {
    Task_CallSlot6C(task);
    if (task->next != NULL) {
        TaskManager_CallSlot6CList2(self, task->next);
    }
}

/* Calls slot 6C of a task and of every task after it in the list. The main loop does this only while the game
 * is not paused. */
extern "C" void TaskManager_CallSlot6CList(TaskLists *self, Task *task) {
    Task_CallSlot6C(task);
    if (task->next != NULL) {
        TaskManager_CallSlot6CList3(self, task->next);
    }
}
#pragma cplusplus reset
