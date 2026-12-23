/* game/engine/system_lw_task.c  0x80014EB0-0x800152DC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

CLwTask *CLwTask_ctor(CLwTask *self, s32 priority);
CLwTask *CLwTask_dtor(CLwTask *self, s16 inCharge);
void TaskManager_Create(void);
void TaskManager_Init(TaskManager *self);
void TaskManager_Remove(TaskManager *self, void *arg1);
void TaskManager_Update(TaskManager *self, s32 mode);
void TaskManager_UpdateList(TaskManager *self, CLwTask *head, s32 runMode);
void __dl__FPv(void *p);
extern TaskManager *g_taskManager;
s32 operator_new(s32 arg0, s32 arg1);
extern void *vtbl_CLwTask[];

/* 80014EB0 size 0x54 proven: sets vtable 802675F0 whose RTTI name is CLwTask, links into manager */
/* Constructor of the base class of all tasks. The task is added to the end of the list for its priority (0 to
 * 3). */
CLwTask *CLwTask_ctor(CLwTask *self, s32 priority) {
    TaskManager *manager;
    CLwTask **tail;
    CLwTask *prev;

    self->state = 0;
    self->vtable = vtbl_CLwTask;
    self->priority = priority;
    self->next = NULL;
    self->prev = NULL;
    manager = g_taskManager;
    /* An empty list: the task is both the first and the last one. */
    if (manager->tails[priority] == NULL) {
        manager->heads[priority] = self;
        manager->tails[priority] = self;
    } else {
        CLwTask *tail = manager->tails[priority];

        tail->next = self;
        manager->tails[priority] = self;
        self->prev = tail;
    }
    return self;
}

/* 80014F04 size 0x68 proven: first method of vtable CLwTask, unlinks from manager */
#define TaskManager_Remove ((void (*)(TaskManager *manager, CLwTask *task))TaskManager_Remove)
/* Destructor of the task base class: takes the task out of the manager's list and frees it when inCharge is
 * above 0. */
CLwTask *CLwTask_dtor(CLwTask *self, s16 inCharge) {
    if (self != NULL) {
        self->vtable = vtbl_CLwTask;
        TaskManager_Remove(g_taskManager, self);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
#undef TaskManager_Remove

/* 80014F6C size 0x38 proven: allocates the 0x20 byte singleton 803B1E88 */
#define g_taskManager (*(s32 *)&g_taskManager)
void TaskManager_Create(void) {
    if ((s32) g_taskManager == 0) {
        g_taskManager = operator_new(0x20, 0);
    }
}
#undef g_taskManager

/* 80014FA4 size 0x28 proven: clears four heads and four tails */
void TaskManager_Init(TaskManager *self) {
    self->heads[0] = NULL;
    self->tails[0] = NULL;
    self->heads[1] = NULL;
    self->tails[1] = NULL;
    self->heads[2] = NULL;
    self->tails[2] = NULL;
    self->heads[3] = NULL;
    self->tails[3] = NULL;
}

/* 80014FCC size 0x90 proven: unlinks a task from its priority list */
void TaskManager_Remove(TaskManager *self, void *arg1) {
    CLwTask *temp_r5;
    CLwTask *temp_r6;

    temp_r5 = M2C_FIELD(arg1, CLwTask **, 0xC);
    temp_r6 = M2C_FIELD(arg1, CLwTask **, 8);
    if ((temp_r5 == NULL) && (temp_r6 == NULL)) {
        self->heads[M2C_FIELD(arg1, s32 *, 4)] = NULL;
        M2C_FIELD(&self->heads[M2C_FIELD(arg1, s32 *, 4)], s32 *, 0x10) = 0;
        return;
    }
    if (temp_r5 != NULL) {
        temp_r5->next = temp_r6;
    } else {
        temp_r6->prev = NULL;
        self->heads[M2C_FIELD(arg1, s32 *, 4)] = temp_r6;
    }
    if ((CLwTask *) M2C_FIELD(arg1, CLwTask **, 8) != NULL) {
        temp_r6->prev = temp_r5;
        return;
    }
    temp_r5->next = NULL;
    M2C_FIELD(&self->heads[M2C_FIELD(arg1, s32 *, 4)], CLwTask **, 0x10) = temp_r5;
}

/* 8001505C size 0x74 proven: updates four lists with mode 0, 1 or 2 from the main loop */
/* Runs the update step of all tasks, one priority list after the other. mode is 0 for the normal game, 1 for
 * the race pause and 2 for the Wii Remote error. */
void TaskManager_Update(TaskManager *self, s32 mode) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->heads[i] != NULL) {
            TaskManager_UpdateList(self, self->heads[i], mode);
        }
    }
}

/* 800150D0 size 0x20C tested: calls slots 50/54/58 for running tasks by mode | live: off: the riders and the rest of what tasks register vanish from the picture while the race runs on */
#pragma push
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
extern "C" void TaskManager_DrawList(TaskLists *self, Task *task, s32 mode);

static inline void DrawTask(Task *task, s32 mode) {
    if (task->state == 6) {
        if (mode == 0) {
            task->OnDraw();
        } else if (mode == 1) {
            task->OnDrawMode1();
        } else {
            task->OnDrawMode2();
        }
    }
}

/* the original calls TaskManager_DrawList; the compiler built its first four turns into this function */
extern "C" void TaskManager_Draw(TaskLists *self, s32 mode) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Task *task = self->heads[i];

        if (task == NULL) {
            continue;
        }
        DrawTask(task, mode);
        task = task->next;
        if (task == NULL) {
            continue;
        }
        DrawTask(task, mode);
        task = task->next;
        if (task == NULL) {
            continue;
        }
        DrawTask(task, mode);
        task = task->next;
        if (task == NULL) {
            continue;
        }
        DrawTask(task, mode);
        if (task->next != NULL) {
            TaskManager_DrawList(self, task->next, mode);
        }
    }
}
#pragma cplusplus reset
#pragma pop
