/* game/engine/system_lw_task__80015B24.c: TaskManager_CallSlot6C. Belongs to game/engine/system_lw_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80015B24 size 0x164 likely: calls slot 6C, only when nothing is paused | live: ran only where expected */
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

static inline void TaskManager_CallSlot6CList4(TaskLists *self, Task *task) {
    Task_CallSlot6C(task);
    if (task->next != NULL) {
        TaskManager_CallSlot6CList3(self, task->next);
    }
}

/* the original calls TaskManager_CallSlot6CList; the compiler built the recursion into itself four times */
extern "C" void TaskManager_CallSlot6C(TaskLists *self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->heads[i] != NULL) {
            TaskManager_CallSlot6CList4(self, self->heads[i]);
        }
    }
}
#pragma cplusplus reset
