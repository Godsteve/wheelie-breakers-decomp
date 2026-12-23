/* game/menu/matchup_match_up_task__800F8CF8.c: CMatchUpTask_ExecRaceSettings. Belongs to game/menu/matchup_match_up_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F8CF8 size 0x2BC proven: state table entry, calls C6000 Exec, stores the values */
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

typedef struct RaceSettings {
    /* 0x000 */ u8 unk0[0x19C];
    /* 0x19C */ u8 isDecided;
} RaceSettings;

class ScreenTask : public TaskBase {
public:
    typedef s32 (ScreenTask::*Func)();

    RaceSettings *raceSettings; /* 0x14 */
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
ScreenTask::Func sEarlierStates[54] = {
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
};

extern "C" {
struct GameData;
extern GameData *gGameData;
extern void *gFontMgr;
void *operator_new(u32 size, s32 heap);
s32 CMatchUpRaceSettings_Exec(RaceSettings *self);
void CMatchUpRaceSettings_dtor(RaceSettings *self, s32 flag);
s32 CMatchUpRaceSettings_GetValue(RaceSettings *self, s32 item);
void FontMgr_ReleaseFont(void *self, s32 font);
void MenuData_Destroy(void);
void GameData_SetMode(GameData *self, s32 mode);
void GameData_SetUnk3208(GameData *self, s32 value);
void GameData_SetLapCount(GameData *self, s32 count);
void GameData_SetCourse(GameData *self, s16 course);
void GameData_SetBgm(GameData *self, s16 bgm);
void GameData_SetupVersus(GameData *self);
void *CRaceGameTask_ctor(void *self, s32 priority);
}

/* Runs the race settings of the match-up menus. Going back opens the opponents (or the recipe choice with four
 * players). When the settings are done, they are stored in the game data and the race starts. */
extern "C" void CMatchUpTask_ExecRaceSettings(ScreenTask *self) {
    /* the current screen is still open */
    if (self->isRunning == 1) {
        self->isRunning = CMatchUpRaceSettings_Exec(self->raceSettings);
    /* the player went back */
    } else if (self->raceSettings->isDecided == 0) {
        switch (self->playerCount) {
            case 1:
            case 2:
            case 3:
                self->initFunc = &ScreenTask::InitOpponentSelect;
                /* returns 0 as soon as the new screen is ready; until then this function comes back here every frame */
                if ((self->*self->initFunc)() == 0) {
                    if (self->raceSettings != NULL) {
                        CMatchUpRaceSettings_dtor(self->raceSettings, 1);
                        self->raceSettings = NULL;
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
                break;
            /* four players had no opponent screen */
            case 4:
                self->initFunc = &ScreenTask::InitRecipeSelect4P;
                if ((self->*self->initFunc)() == 0) {
                    if (self->raceSettings != NULL) {
                        CMatchUpRaceSettings_dtor(self->raceSettings, 1);
                        self->raceSettings = NULL;
                    }
                    {
                        ScreenTask::Func exec;
                        ScreenTask::Func draw;

                        draw = &ScreenTask::DrawRecipeSelect4P;
                        exec = &ScreenTask::ExecRecipeSelect4P;
                        self->isRunning = 1;
                        self->execFunc = exec;
                        self->drawFunc = draw;
                    }
                }
                break;
        }
    } else {
        GameData *gameData;
        void *task;

        /* start the race: free the menu files and fonts first */
        FontMgr_ReleaseFont(gFontMgr, 1);
        FontMgr_ReleaseFont(gFontMgr, 2);
        MenuData_Destroy();
        gameData = gGameData;
        /* values of the settings: 0 rule, 1 course, 2 laps, 3 music */
        GameData_SetMode(gameData, 2);
        GameData_SetUnk3208(gameData, CMatchUpRaceSettings_GetValue(self->raceSettings, 0));
        GameData_SetLapCount(gameData, CMatchUpRaceSettings_GetValue(self->raceSettings, 2));
        GameData_SetCourse(gameData, CMatchUpRaceSettings_GetValue(self->raceSettings, 1));
        GameData_SetBgm(gameData, CMatchUpRaceSettings_GetValue(self->raceSettings, 3));
        GameData_SetupVersus(gameData);
        if (self->raceSettings != NULL) {
            CMatchUpRaceSettings_dtor(self->raceSettings, 1);
            self->raceSettings = NULL;
        }
        /* create the race task and wait for its end (slot 14) */
        task = operator_new(0x28, 1);
        if (task != NULL) {
            task = CRaceGameTask_ctor(task, 2);
        }
        self->child = task;
        if (self->child != NULL) {
            self->f14();
        }
    }
}
#pragma cplusplus reset
