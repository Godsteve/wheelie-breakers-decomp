/* game/engine/system_lw_task_part4.c  0x80015AA8-0x80015B24. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 CLwTask_OnDrawLate(void);
s32 CLwTask_OnDrawLateMode1(void);
s32 CLwTask_OnDrawLateMode2(void);
void TaskManager_PostUpdate(TaskManager *self);
void TaskManager_PostUpdateList(TaskManager *self, CLwTask *head);

/* 80015AA8 size 0x8 likely: default slot 5C | live: ran only where expected */
s32 CLwTask_OnDrawLate(void) {
    return 0;
}

/* 80015AB0 size 0x8 tested: default slot 60 | live: counted: run only while the race is paused (R3) or the pause menu shows, 0 calls otherwise. Mode 1 = pause */
s32 CLwTask_OnDrawLateMode1(void) {
    return 0;
}

/* 80015AB8 size 0x8 tested: default slot 64 | live: counted: ran exactly while the Wii Remote error screen was shown. Mode 2 = error pause */
s32 CLwTask_OnDrawLateMode2(void) {
    return 0;
}

/* 80015AC0 size 0x64 proven: runs the state transitions for four lists */
/* Runs the state change step of all tasks after their updates, one priority list after the other. */
void TaskManager_PostUpdate(TaskManager *self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->heads[i] != NULL) {
            TaskManager_PostUpdateList(self, self->heads[i]);
        }
    }
}
