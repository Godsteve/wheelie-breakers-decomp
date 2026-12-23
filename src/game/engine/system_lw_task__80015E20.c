/* game/engine/system_lw_task__80015E20.c: TaskManager_PostUpdateList. Belongs to game/engine/system_lw_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80015E20 size 0x118 proven: calls slot 68 and then moves the state (jumptable 80267454) */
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
/* calls slot 68, then moves the requested states on */
extern "C" void TaskManager_PostUpdateList(TaskLists *self, Task *task) {
    switch (task->state) {
    case 0:
        break;
    case 6:
    case 8:
    case 16:
        task->OnPostUpdate();
        break;
    }
    if (task->next != NULL) {
        TaskManager_PostUpdateList(self, task->next);
    }
    switch (task->state) {
    case 0:
        task->state = 1;
        break;
    case 1:
        task->state = 2;
        break;
    case 3:
        task->state = 6;
        break;
    case 5:
        task->state = 6;
        break;
    case 11:
        task->state = 3;
        break;
    case 12:
        task->state = 4;
        break;
    case 13:
        task->state = 5;
        break;
    case 14:
        task->state = 6;
        break;
    case 15:
        task->state = 7;
        break;
    case 16:
        task->state = 8;
        break;
    }
}
#pragma cplusplus reset
