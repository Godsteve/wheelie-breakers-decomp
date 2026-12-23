/* game/engine/system_lw_task__800158AC.c: TaskManager_DrawLateList. Belongs to game/engine/system_lw_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800158AC size 0x1FC likely: recursive helper of TaskManager_DrawLate | live: ran only where expected */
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
extern "C" void TaskManager_DrawLateList(TaskLists *self, Task *task, s32 mode);

static inline void TaskManager_DrawLateList1(TaskLists *self, Task *task, s32 mode) {
    if (task->state == 6) {
        if (mode == 0) {
            task->OnDrawLate();
        } else if (mode == 1) {
            task->OnDrawLateMode1();
        } else {
            task->OnDrawLateMode2();
        }
    }
    if (task->next != NULL) {
        TaskManager_DrawLateList(self, task->next, mode);
    }
}

static inline void TaskManager_DrawLateList2(TaskLists *self, Task *task, s32 mode) {
    if (task->state == 6) {
        if (mode == 0) {
            task->OnDrawLate();
        } else if (mode == 1) {
            task->OnDrawLateMode1();
        } else {
            task->OnDrawLateMode2();
        }
    }
    if (task->next != NULL) {
        TaskManager_DrawLateList1(self, task->next, mode);
    }
}

static inline void TaskManager_DrawLateList3(TaskLists *self, Task *task, s32 mode) {
    if (task->state == 6) {
        if (mode == 0) {
            task->OnDrawLate();
        } else if (mode == 1) {
            task->OnDrawLateMode1();
        } else {
            task->OnDrawLateMode2();
        }
    }
    if (task->next != NULL) {
        TaskManager_DrawLateList2(self, task->next, mode);
    }
}

/* Second drawing pass for every running task (state 6) of a list. mode: 0 normal, 1 race pause, other values
 * the Wii Remote error. */
extern "C" void TaskManager_DrawLateList(TaskLists *self, Task *task, s32 mode) {
    if (task->state == 6) {
        if (mode == 0) {
            task->OnDrawLate();
        } else if (mode == 1) {
            task->OnDrawLateMode1();
        } else {
            task->OnDrawLateMode2();
        }
    }
    if (task->next != NULL) {
        TaskManager_DrawLateList3(self, task->next, mode);
    }
}
#pragma cplusplus reset
