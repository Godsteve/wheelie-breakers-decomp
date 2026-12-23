/* game/engine/system_lw_task__800154E8.c: TaskManager_UpdateList. Belongs to game/engine/system_lw_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800154E8 size 0x168 proven: recursive switch on task state (jumptable 80267320) */
#include "wb/engine.h"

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
/* Calls the function that belongs to the state of a task and then goes on with the next task in the list. mode
 * is 0 for normal, 1 for the race pause and 2 for the Wii Remote error. */
extern "C" void TaskManager_UpdateList(TaskLists *self, Task *task, s32 mode) {
    switch (task->state) {
    case 0:
        break;
    case 1:
        task->OnInit();
        break;
    case 2:
        task->OnLoadWait();
        break;
    case 3:
        task->OnStart();
        break;
    case 4:
        task->OnSleep();
        break;
    case 5:
        task->OnWake();
        break;
    /* State 6 = running. The mode selects which update function is called. */
    case 6:
        if (mode == 0) {
            task->OnUpdate();
        } else if (mode == 1) {
            task->OnUpdateMode1();
        } else if (mode == 2) {
            task->OnUpdateMode2();
        }
        break;
    /* State 7 = waiting for a child task, 8 = ending; both call OnEnd. */
    case 7:
    case 8:
        task->OnEnd();
        break;
    }
    if (task->next != NULL) {
        TaskManager_UpdateList(self, task->next, mode);
    }
}
#pragma cplusplus reset
