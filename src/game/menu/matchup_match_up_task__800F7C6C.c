/* game/menu/matchup_match_up_task__800F7C6C.c: CMatchUpTask_Exec. Belongs to game/menu/matchup_match_up_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F7C6C size 0x134 proven: vtable slot +44 of RTTI class CMatchUpTask */
#include "wb/menu.h"

#pragma cplusplus on
class TaskBase {
public:
    s32 state_;           /* 0x0 */
    s32 priority;         /* 0x4 */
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

class ScreenTask : public TaskBase {
public:
    typedef s32 (ScreenTask::*Func)();

    void *raceSettings; /* 0x14 */
    void *entry;        /* 0x18 */
    void *opponentSelect; /* 0x1C */
    void *mainCpuSelect;  /* 0x20 */
    void *recipeSelect2P; /* 0x24 */
    void *recipeSelect; /* 0x28 */
    u8 unk2C_[8];
    void *runnerSelect; /* 0x34 */
    void *child;          /* 0x38 */
    u8 isRunning;         /* 0x3C */
    s32 entryStep;        /* 0x40 */
    s32 playerCount;      /* 0x44 */
    s32 isLoading;        /* 0x48 */
    Func initFunc;        /* 0x4C */
    Func execFunc;        /* 0x58 */
    Func drawFunc;        /* 0x64 */
    s32 InitEntry();
    s32 DrawEntry();
    s32 ExecEntry();
    s32 InitRaceSettings();
    s32 DrawRaceSettings();
    s32 ExecRaceSettings();
};

/* the constants of the functions before this one */
ScreenTask::Func sEarlierStates[3] = {
    &ScreenTask::InitEntry,
    &ScreenTask::DrawEntry,
    &ScreenTask::ExecEntry,
};

extern "C" {
extern void *gMenuData;
extern void *gTextData;
extern void *gFontMgr;
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
}

/* Runs every frame for the match-up task. Normally calls the exec function of the current screen. After a race
 * the menu files must be loaded again first; then the race settings become the current screen. Always returns
 * 0. */
extern "C" s32 CMatchUpTask_Exec(ScreenTask *self) {
    if (self->isLoading == 0) {
        (self->*self->execFunc)();
    /* after a race: wait for menu files, texts and both fonts */
    } else if (self->isLoading == 1) {
        MenuData_Update(gMenuData);
        if (MenuData_IsReady(gMenuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1)
            && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            /* continue at the race settings */
            self->initFunc = &ScreenTask::InitRaceSettings;
            {
                ScreenTask::Func exec;
                ScreenTask::Func draw;

                draw = &ScreenTask::DrawRaceSettings;
                exec = &ScreenTask::ExecRaceSettings;
                self->isRunning = 1;
                self->execFunc = exec;
                self->drawFunc = draw;
            }
            /* task state 2 = loading, so WaitLoad calls the new init function until it is ready */
            self->state_ = 2;
            self->isLoading = 0;
        }
    }
    return 0;
}
#pragma cplusplus reset
