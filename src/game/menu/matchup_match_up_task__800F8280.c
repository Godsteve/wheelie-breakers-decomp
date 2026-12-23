/* game/menu/matchup_match_up_task__800F8280.c: CMatchUpTask_ExecEntry. Belongs to game/menu/matchup_match_up_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F8280 size 0x2E0 proven: state table entry, next state by mode */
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

typedef struct MatchUpEntry {
    /* 0x000 */ u8 unk0[0x24C];
    /* 0x24C */ s32 playerCount;
    /* 0x250 */ u8 unk250[0x105];
    /* 0x355 */ u8 isDecided;
} MatchUpEntry;

class ScreenTask : public TaskBase {
public:
    typedef s32 (ScreenTask::*Func)();

    void *raceSettings; /* 0x14 */
    MatchUpEntry *entry;        /* 0x18 */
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
    s32 InitRunnerSelect();
    s32 DrawRunnerSelect();
    s32 ExecRunnerSelect();
};

/* the constants of the functions before this one */
ScreenTask::Func sEarlierStates[6] = {
    &ScreenTask::InitEntry,
    &ScreenTask::DrawEntry,
    &ScreenTask::ExecEntry,
    &ScreenTask::InitRaceSettings,
    &ScreenTask::DrawRaceSettings,
    &ScreenTask::ExecRaceSettings,
};

extern "C" {
struct GameData;
extern GameData *gGameData;
s32 CMatchUpEntry_Exec(MatchUpEntry *self);
void CMatchUpEntry_dtor(MatchUpEntry *self, s32 flag);
void GameData_SetPlayerCount(GameData *self, s32 count);
void GameData_SetRacerCount(GameData *self, s32 count);
}

/* Runs the entry screen of the match-up menus. When it is finished the task ends (player went back) or the
 * number of players is stored and the Duel Runner choice opens. */
extern "C" void CMatchUpTask_ExecEntry(ScreenTask *self) {
    /* the current screen is still open */
    if (self->isRunning == 1) {
        self->isRunning = CMatchUpEntry_Exec(self->entry);
    /* the player went back: end the match-up task (slot 28) */
    } else if (self->entry->isDecided == 0) {
        self->f28();
    } else {
        GameData *gameData;

        /* store the number of players in the game data */
        self->playerCount = self->entry->playerCount;
        gameData = gGameData;
        GameData_SetPlayerCount(gameData, self->playerCount);
        GameData_SetRacerCount(gameData, self->playerCount);
        /* all cases do the same: open the Duel Runner choice and free the entry screen */
        switch (self->playerCount) {
            case 1:
                self->initFunc = &ScreenTask::InitRunnerSelect;
                /* returns 0 as soon as the new screen is ready; until then this function comes back here every frame */
                if ((self->*self->initFunc)() == 0) {
                    {
                        ScreenTask::Func exec;
                        ScreenTask::Func draw;

                        draw = &ScreenTask::DrawRunnerSelect;
                        exec = &ScreenTask::ExecRunnerSelect;
                        self->isRunning = 1;
                        self->execFunc = exec;
                        self->drawFunc = draw;
                    }
                    if (self->entry != NULL) {
                        CMatchUpEntry_dtor(self->entry, 1);
                        self->entry = NULL;
                    }
                    self->entryStep = self->playerCount;
                }
                break;
            case 2:
                self->initFunc = &ScreenTask::InitRunnerSelect;
                if ((self->*self->initFunc)() == 0) {
                    {
                        ScreenTask::Func exec;
                        ScreenTask::Func draw;

                        draw = &ScreenTask::DrawRunnerSelect;
                        exec = &ScreenTask::ExecRunnerSelect;
                        self->isRunning = 1;
                        self->execFunc = exec;
                        self->drawFunc = draw;
                    }
                    if (self->entry != NULL) {
                        CMatchUpEntry_dtor(self->entry, 1);
                        self->entry = NULL;
                    }
                    self->entryStep = self->playerCount;
                }
                break;
            case 3:
            case 4:
                self->initFunc = &ScreenTask::InitRunnerSelect;
                if ((self->*self->initFunc)() == 0) {
                    {
                        ScreenTask::Func exec;
                        ScreenTask::Func draw;

                        draw = &ScreenTask::DrawRunnerSelect;
                        exec = &ScreenTask::ExecRunnerSelect;
                        self->isRunning = 1;
                        self->execFunc = exec;
                        self->drawFunc = draw;
                    }
                    if (self->entry != NULL) {
                        CMatchUpEntry_dtor(self->entry, 1);
                        self->entry = NULL;
                    }
                    self->entryStep = self->playerCount;
                }
                break;
        }
    }
}
#pragma cplusplus reset
