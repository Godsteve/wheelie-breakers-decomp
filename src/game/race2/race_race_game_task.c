/* game/race2/race_race_game_task.c  0x80091E0C-0x80091E58. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"


/* 80091E0C size 0x4C proven: installs vtable of RTTI CRaceGameTask */
extern void *CRaceGameTask_vtable[];
typedef struct CRaceGameTask {
    s32 link[4]; /* 0x0 */
    void **vtable; /* 0x10 */
    void *race; /* 0x14 */
    void *resource; /* 0x18 */
    s32 state; /* 0x1C */
    void *courseFile; /* 0x20 */
} CRaceGameTask;
void *CLwTask_ctor(void *task, s32 priority);

/* Constructor of the race task. */
CRaceGameTask *CRaceGameTask_ctor(CRaceGameTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->vtable = CRaceGameTask_vtable;
    self->race = NULL;
    self->resource = NULL;
    self->courseFile = NULL;
    return self;
}
