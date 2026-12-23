/* game/menu/matchup_match_up_task__800F8FB4.c: CMatchUpTask_ExecOpponentSelect. Belongs to game/menu/matchup_match_up_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F8FB4 size 0x328 proven: state table entry, calls C5000 Exec */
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

typedef struct OpponentSelect {
    /* 0x000 */ u8 unk0[0x354];
    /* 0x354 */ u8 isDecided;
} OpponentSelect;

class ScreenTask : public TaskBase {
public:
    typedef s32 (ScreenTask::*Func)();

    void *raceSettings; /* 0x14 */
    void *entry;        /* 0x18 */
    OpponentSelect *opponentSelect; /* 0x1C */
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
    s32 InitRunnerSelect();
    s32 DrawRunnerSelect();
    s32 ExecRunnerSelect();
    s32 InitOpponentSelect();
    s32 DrawOpponentSelect();
    s32 ExecOpponentSelect();
    s32 InitRecipeSelect1P();
    s32 DrawRecipeSelect1P();
    s32 ExecRecipeSelect1P();
    s32 InitRecipeSelect2P();
    s32 DrawRecipeSelect2P();
    s32 ExecRecipeSelect2P();
    s32 InitRecipeSelect4P();
    s32 DrawRecipeSelect4P();
    s32 ExecRecipeSelect4P();
};

/* the constants of the functions before this one */
ScreenTask::Func sEarlierStates[60] = {
    &ScreenTask::InitEntry,
    &ScreenTask::DrawEntry,
    &ScreenTask::ExecEntry,
    &ScreenTask::InitRaceSettings,
    &ScreenTask::DrawRaceSettings,
    &ScreenTask::ExecRaceSettings,
    &ScreenTask::InitRunnerSelect,
    &ScreenTask::DrawRunnerSelect,
    &ScreenTask::ExecRunnerSelect,
    &ScreenTask::InitRunnerSelect,
    &ScreenTask::DrawRunnerSelect,
    &ScreenTask::ExecRunnerSelect,
    &ScreenTask::InitRunnerSelect,
    &ScreenTask::DrawRunnerSelect,
    &ScreenTask::ExecRunnerSelect,
    &ScreenTask::InitRunnerSelect,
    &ScreenTask::DrawRunnerSelect,
    &ScreenTask::ExecRunnerSelect,
    &ScreenTask::InitOpponentSelect,
    &ScreenTask::DrawOpponentSelect,
    &ScreenTask::ExecOpponentSelect,
    &ScreenTask::InitRunnerSelect,
    &ScreenTask::DrawRunnerSelect,
    &ScreenTask::ExecRunnerSelect,
    &ScreenTask::InitOpponentSelect,
    &ScreenTask::DrawOpponentSelect,
    &ScreenTask::ExecOpponentSelect,
    &ScreenTask::InitRunnerSelect,
    &ScreenTask::DrawRunnerSelect,
    &ScreenTask::ExecRunnerSelect,
    &ScreenTask::InitOpponentSelect,
    &ScreenTask::DrawOpponentSelect,
    &ScreenTask::ExecOpponentSelect,
    &ScreenTask::InitRaceSettings,
    &ScreenTask::DrawRaceSettings,
    &ScreenTask::ExecRaceSettings,
    &ScreenTask::InitEntry,
    &ScreenTask::DrawEntry,
    &ScreenTask::ExecEntry,
    &ScreenTask::InitRecipeSelect1P,
    &ScreenTask::DrawRecipeSelect1P,
    &ScreenTask::ExecRecipeSelect1P,
    &ScreenTask::InitEntry,
    &ScreenTask::DrawEntry,
    &ScreenTask::ExecEntry,
    &ScreenTask::InitRecipeSelect2P,
    &ScreenTask::DrawRecipeSelect2P,
    &ScreenTask::ExecRecipeSelect2P,
    &ScreenTask::InitEntry,
    &ScreenTask::DrawEntry,
    &ScreenTask::ExecEntry,
    &ScreenTask::InitRecipeSelect4P,
    &ScreenTask::DrawRecipeSelect4P,
    &ScreenTask::ExecRecipeSelect4P,
    &ScreenTask::InitOpponentSelect,
    &ScreenTask::DrawOpponentSelect,
    &ScreenTask::ExecOpponentSelect,
    &ScreenTask::InitRecipeSelect4P,
    &ScreenTask::DrawRecipeSelect4P,
    &ScreenTask::ExecRecipeSelect4P,
};

extern "C" {
s32 CMatchUpOpponentSelect_Exec(OpponentSelect *self);
void CMatchUpOpponentSelect_dtor(OpponentSelect *self, s32 flag);
}

/* Runs the choice of computer opponents. Going back opens the recipe choice again, a finished choice opens the
 * race settings. */
extern "C" void CMatchUpTask_ExecOpponentSelect(ScreenTask *self) {
    /* the current screen is still open */
    if (self->isRunning == 1) {
        self->isRunning = CMatchUpOpponentSelect_Exec(self->opponentSelect);
    /* the player went back */
    } else if (self->opponentSelect->isDecided == 0) {
        /* all cases do the same: open the recipe choice and free this screen */
        switch (self->playerCount) {
            case 1:
                self->initFunc = &ScreenTask::InitRecipeSelect4P;
                /* returns 0 as soon as the new screen is ready; until then this function comes back here every frame */
                if ((self->*self->initFunc)() == 0) {
                    {
                        ScreenTask::Func exec;
                        ScreenTask::Func draw;

                        draw = &ScreenTask::DrawRecipeSelect4P;
                        exec = &ScreenTask::ExecRecipeSelect4P;
                        self->isRunning = 1;
                        self->execFunc = exec;
                        self->drawFunc = draw;
                    }
                    if (self->opponentSelect != NULL) {
                        CMatchUpOpponentSelect_dtor(self->opponentSelect, 1);
                        self->opponentSelect = NULL;
                    }
                }
                break;
            case 2:
                self->initFunc = &ScreenTask::InitRecipeSelect4P;
                if ((self->*self->initFunc)() == 0) {
                    {
                        ScreenTask::Func exec;
                        ScreenTask::Func draw;

                        draw = &ScreenTask::DrawRecipeSelect4P;
                        exec = &ScreenTask::ExecRecipeSelect4P;
                        self->isRunning = 1;
                        self->execFunc = exec;
                        self->drawFunc = draw;
                    }
                    if (self->opponentSelect != NULL) {
                        CMatchUpOpponentSelect_dtor(self->opponentSelect, 1);
                        self->opponentSelect = NULL;
                    }
                }
                break;
            case 3:
            case 4:
                self->initFunc = &ScreenTask::InitRecipeSelect4P;
                if ((self->*self->initFunc)() == 0) {
                    {
                        ScreenTask::Func exec;
                        ScreenTask::Func draw;

                        draw = &ScreenTask::DrawRecipeSelect4P;
                        exec = &ScreenTask::ExecRecipeSelect4P;
                        self->isRunning = 1;
                        self->execFunc = exec;
                        self->drawFunc = draw;
                    }
                    if (self->opponentSelect != NULL) {
                        CMatchUpOpponentSelect_dtor(self->opponentSelect, 1);
                        self->opponentSelect = NULL;
                    }
                }
                break;
        }
    } else {
        /* opponents chosen: open the race settings */
        self->initFunc = &ScreenTask::InitRaceSettings;
        if ((self->*self->initFunc)() == 0) {
            if (self->opponentSelect != NULL) {
                CMatchUpOpponentSelect_dtor(self->opponentSelect, 1);
                self->opponentSelect = NULL;
            }
            {
                ScreenTask::Func exec;
                ScreenTask::Func draw;

                draw = &ScreenTask::DrawRaceSettings;
                exec = &ScreenTask::ExecRaceSettings;
                self->isRunning = 1;
                self->execFunc = exec;
                self->drawFunc = draw;
            }
        }
    }
}
#pragma cplusplus reset
