/* game/menu/matchup_match_up_task.c  0x800F7900-0x800F7C18. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 **CDekkiSelectMainCpu_dtor(s32 **arg0, s32 arg1);
void CLwTask_ctor(CLwTask *self, s32 arg1);
void *CLwTask_dtor(void *arg0, s32 arg1);
s32 CMatchUpEntry_dtor(s32 arg0, s32 arg1);
s32 CMatchUpOpponentSelect_dtor(s32 arg0, s32 arg1);
s32 CMatchUpRaceSettings_dtor(s32 arg0, s32 arg1);
s32 CMatchUpRecipeSelect2P_dtor(s32 arg0, s32 arg1);
s32 CMatchUpRecipeSelect4P_dtor(s32 arg0, s32 arg1);
s32 CMatchUpRunnerSelect_dtor(s32 arg0, s32 arg1);
void CMatchUpTask_ReleaseScreens(CMatchUpTask *self);
void *CMatchUpTask_ctor(CMatchUpTask *self, s32 priority);
void *CMatchUpTask_dtor(CMatchUpTask *self, s32 destroy);
s32 CMatchUpUnkScreen_dtor(s32 arg0, s32 arg1);
s32 CMatchUpUnkWindow_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *__vt__CMatchUpTask[];
extern MatchUpState lbl_80260BD8;

/* 800F7900 size 0xC8 proven: writes RTTI vtable of CMatchUpTask */
/* Constructor of the task that leads through the match-up menus. No screen exists yet and the three member
 * function pointers (init, exec, draw) are empty. priority is passed on to CLwTask. */
void *CMatchUpTask_ctor(CMatchUpTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CMatchUpTask;
    /* one pointer per screen; only the current screen exists */
    self->raceSettings = NULL;
    self->entry = NULL;
    self->opponentSelect = NULL;
    self->unk2C = NULL;
    self->unk30 = NULL;
    self->runnerSelect = NULL;
    self->recipeSelect1P = NULL;
    self->recipeSelect2P = NULL;
    self->recipeSelect4P = NULL;
    self->child = NULL;
    /* empty member function pointers, set by the Init function */
    self->init = lbl_80260BD8;
    self->exec = lbl_80260BD8;
    self->draw = lbl_80260BD8;
    /* start values: +3C the screen is running, +44 one player */
    self->unk3C = 1;
    self->unk40 = 2;
    self->unk44 = 1;
    return self;
}

/* 800F79C8 size 0x6C proven: vtable slot +08 of RTTI class CMatchUpTask */
/* Destructor of the match-up task: frees all screens that are still open, then the CLwTask base. Frees the
 * memory too if destroy is above 0. */
void *CMatchUpTask_dtor(CMatchUpTask *self, s32 destroy) {
    if (self != NULL) {
        self->base.vtable = __vt__CMatchUpTask;
        CMatchUpTask_ReleaseScreens(self);
        CLwTask_dtor(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800F7A34 size 0xBC proven: vtable slot +30 of RTTI class CMatchUpTask */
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
};


extern "C" {
void MatchUpEntry_ClearSelection(void);
}

/* Starts the match-up menus: clears the choices of all players and makes the entry screen (players join) the
 * current screen. Always returns 0. */
extern "C" s32 CMatchUpTask_Init(ScreenTask *self) {
    MatchUpEntry_ClearSelection();
    /* a screen is a set of three functions: init (load), exec (every frame) and draw */
    self->initFunc = &ScreenTask::InitEntry;
    {
        ScreenTask::Func exec;
        ScreenTask::Func draw;

        draw = &ScreenTask::DrawEntry;
        exec = &ScreenTask::ExecEntry;
        self->isRunning = 1;
        self->execFunc = exec;
        self->drawFunc = draw;
    }
    self->isLoading = 0;
    return 0;
}
#pragma cplusplus reset

/* 800F7AF0 size 0x128 proven: deletes screens +14,+18,+1c,+2c,+30,+34,+20,+24,+28 */
void CMatchUpTask_ReleaseScreens(CMatchUpTask *self) {
    void *temp_r0;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;

    temp_r0 = self->raceSettings;
    if (temp_r0 != NULL) {
        CMatchUpRaceSettings_dtor((s32) temp_r0, 1);
        self->raceSettings = NULL;
    }
    temp_r3 = self->entry;
    if (temp_r3 != NULL) {
        CMatchUpEntry_dtor((s32) temp_r3, 1);
        self->entry = NULL;
    }
    temp_r3_2 = self->opponentSelect;
    if (temp_r3_2 != NULL) {
        CMatchUpOpponentSelect_dtor((s32) temp_r3_2, 1);
        self->opponentSelect = NULL;
    }
    temp_r3_3 = self->unk2C;
    if (temp_r3_3 != NULL) {
        CMatchUpUnkWindow_dtor((s32) temp_r3_3, 1);
        self->unk2C = NULL;
    }
    temp_r3_4 = self->unk30;
    if (temp_r3_4 != NULL) {
        CMatchUpUnkScreen_dtor((s32) temp_r3_4, 1);
        self->unk30 = NULL;
    }
    temp_r3_5 = self->runnerSelect;
    if (temp_r3_5 != NULL) {
        CMatchUpRunnerSelect_dtor((s32) temp_r3_5, 1);
        self->runnerSelect = NULL;
    }
    temp_r3_6 = self->recipeSelect1P;
    if (temp_r3_6 != NULL) {
        CDekkiSelectMainCpu_dtor((s32 **) temp_r3_6, 1);
        self->recipeSelect1P = NULL;
    }
    temp_r3_7 = self->recipeSelect2P;
    if (temp_r3_7 != NULL) {
        CMatchUpRecipeSelect2P_dtor((s32) temp_r3_7, 1);
        self->recipeSelect2P = NULL;
    }
    temp_r3_8 = self->recipeSelect4P;
    if (temp_r3_8 != NULL) {
        CMatchUpRecipeSelect4P_dtor((s32) temp_r3_8, 1);
        self->recipeSelect4P = NULL;
    }
}
