/* game/menu/matchup_match_up_task__800F7DA0.c: CMatchUpTask_Draw. Belongs to game/menu/matchup_match_up_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F7DA0 size 0x38 proven: vtable slot +68 of RTTI class CMatchUpTask */
#include "wb/menu.h"

#pragma cplusplus on
class TaskBase {
public:
    s32 state_;         /* 0x0 */
    s32 priority;       /* 0x4 */
    TaskBase *next;       /* 0x8 */
    TaskBase *prev;       /* 0xC */
    virtual ~TaskBase();  /* vtable at 0x10 */
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual s32 f2C();  /* true when the task is finished */
};

class RaceTask : public TaskBase {
public:
    u8 unk14_[0x10];
    s32 result;         /* 0x24 */
};

class ScreenTask : public TaskBase {
public:
    void *raceSettings; /* 0x14 */
    void *entry;        /* 0x18 */
    void *opponentSelect; /* 0x1C */
    class MainCpuSelect *mainCpuSelect; /* 0x20 */
    void *recipeSelect2P; /* 0x24 */
    void *recipeSelect; /* 0x28 */
    u8 unk2C_[0xC];
    RaceTask *child;    /* 0x38 */
    u8 isRunning;       /* 0x3C */
    s32 entryStep;      /* 0x40 */
    s32 playerCount;    /* 0x44 */
    s32 isLoading;      /* 0x48 */
    s32 (ScreenTask::*initFunc)(); /* 0x4C */
    s32 (ScreenTask::*execFunc)(); /* 0x58 */
    s32 (ScreenTask::*drawFunc)(); /* 0x64 */
};

/* Draws the current match-up screen, unless the menu files are still being loaded after a race. Always returns
 * 0. */
extern "C" s32 CMatchUpTask_Draw(ScreenTask *self) {
    if (self->isLoading == 0) {
        (self->*self->drawFunc)();
    }
    return 0;
}
#pragma cplusplus reset
