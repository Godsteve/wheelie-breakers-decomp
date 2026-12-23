/* game/race2/race_race_game_task_part2.c  0x80091F20-0x80091F74. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 CRaceGameTask_OnInit(void *arg0);

/* 80091F20 size 0x10 proven: vtable+30 */
s32 CRaceGameTask_OnInit(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    return 0;
}

/* 80091F30 size 0x44 proven: vtable+34 */
#pragma cplusplus on
extern "C" {
/* scene task base: the vtable pointer sits behind the task's list fields */
class CTask {
public:
    s32 link[4];
    virtual ~CTask();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void Start(); /* +1C */
    virtual void v20();
    virtual void v24();
    virtual void Finish(); /* +28 */
};
void CRaceGameTask_SetupRace(void *self);
s32 CRaceGameTask_OnLoad(CTask *self);

/* Prepares the race from the game settings and starts the task. */
s32 CRaceGameTask_OnLoad(CTask *self) {
    CRaceGameTask_SetupRace(self);
    self->Start();
    return 0;
}
}
