/* game/menu/matchup_match_up_task__800F8724.c: CMatchUpTask_ExecRecipeSelect2P. Belongs to game/menu/matchup_match_up_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F8724 size 0x1B0 likely: state table entry, third slot of the C3210 triple | live: not reached */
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

typedef struct RecipeSelect4P {
    /* 0x000 */ u8 unk0[0x78C];
    /* 0x78C */ u8 isDecided;
} RecipeSelect4P;

class ScreenTask : public TaskBase {
public:
    typedef s32 (ScreenTask::*Func)();

    void *raceSettings; /* 0x14 */
    void *entry;        /* 0x18 */
    void *opponentSelect; /* 0x1C */
    void *mainCpuSelect;  /* 0x20 */
    void *recipeSelect2P; /* 0x24 */
    RecipeSelect4P *recipeSelect; /* 0x28 */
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
};

/* the constants of the functions before this one */
ScreenTask::Func sEarlierStates[21] = {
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
};

extern "C" {
s32 CMatchUpRecipeSelect4P_Exec(RecipeSelect4P *self);
void CMatchUpRecipeSelect4P_dtor(RecipeSelect4P *self, s32 flag);
void CMatchUpRecipeSelect2P_dtor(void *self, s32 flag);
}

/* Runs the recipe choice for two players: back to the Duel Runner choice, or on to the opponents. It uses the
 * screen for up to four players, while its last part frees the older two player screen. Nothing seems to select
 * this function any more. */
extern "C" void CMatchUpTask_ExecRecipeSelect2P(ScreenTask *self) {
    /* the current screen is still open */
    if (self->isRunning == 1) {
        self->isRunning = CMatchUpRecipeSelect4P_Exec(self->recipeSelect);
    /* the player went back: open the Duel Runner choice again */
    } else if (self->recipeSelect->isDecided == 0) {
        self->initFunc = &ScreenTask::InitRunnerSelect;
        /* returns 0 as soon as the new screen is ready; until then this function comes back here every frame */
        if ((self->*self->initFunc)() == 0) {
            if (self->recipeSelect != NULL) {
                CMatchUpRecipeSelect4P_dtor(self->recipeSelect, 1);
                self->recipeSelect = NULL;
            }
            {
                ScreenTask::Func exec;
                ScreenTask::Func draw;

                draw = &ScreenTask::DrawRunnerSelect;
                exec = &ScreenTask::ExecRunnerSelect;
                self->isRunning = 1;
                self->execFunc = exec;
                self->drawFunc = draw;
            }
        }
    } else {
        /* decks chosen: open the choice of computer opponents */
        self->initFunc = &ScreenTask::InitOpponentSelect;
        if ((self->*self->initFunc)() == 0) {
            /* frees the two player screen (+24), not recipeSelect (+28) */
            if (self->recipeSelect2P != NULL) {
                CMatchUpRecipeSelect2P_dtor(self->recipeSelect2P, 1);
                self->recipeSelect2P = NULL;
            }
            {
                ScreenTask::Func exec;
                ScreenTask::Func draw;

                draw = &ScreenTask::DrawOpponentSelect;
                exec = &ScreenTask::ExecOpponentSelect;
                self->isRunning = 1;
                self->execFunc = exec;
                self->drawFunc = draw;
            }
        }
    }
}
#pragma cplusplus reset
