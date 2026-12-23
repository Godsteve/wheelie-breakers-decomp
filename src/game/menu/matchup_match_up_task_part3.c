/* game/menu/matchup_match_up_task_part3.c  0x800F803C-0x800F8280. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpOpponentSelect_Load(void);
s32 CMatchUpOpponentSelect_WaitLoad(void *arg0);
s32 CMatchUpOpponentSelect_ctor(void *arg0);
void CMatchUpRaceSettings_Load(void);
s32 CMatchUpRaceSettings_WaitLoad(void *arg0);
s32 CMatchUpRaceSettings_ctor(void *arg0);
void CMatchUpRecipeSelect2P_Load(void);
s32 CMatchUpRecipeSelect2P_WaitLoad(void *arg0);
s32 CMatchUpRecipeSelect2P_ctor(void *arg0);
void CMatchUpRecipeSelect4P_Load(void);
s32 CMatchUpRecipeSelect4P_WaitLoad(void *arg0);
s32 CMatchUpRecipeSelect4P_ctor(void *arg0);
void CMatchUpRunnerSelect_Load(void);
s32 CMatchUpRunnerSelect_WaitLoad(void *arg0);
s32 CMatchUpRunnerSelect_ctor(void *arg0);
s32 CMatchUpTask_InitOpponentSelect(CMatchUpTask *self);
s32 CMatchUpTask_InitRaceSettings(CMatchUpTask *self);
s32 CMatchUpTask_InitRecipeSelect2P(CMatchUpTask *self);
s32 CMatchUpTask_InitRecipeSelect4P(CMatchUpTask *self);
s32 CMatchUpTask_InitRunnerSelect(CMatchUpTask *self);
s32 operator_new(s32 arg0, s32 arg1);

/* 800F803C size 0x74 proven: state table entry, creates C3210 screen */
s32 CMatchUpTask_InitRecipeSelect2P(CMatchUpTask *self) {
    s32 var_r3;
    void *temp_r0;

    temp_r0 = self->recipeSelect2P;
    if (temp_r0 == NULL) {
        var_r3 = operator_new(0x538, 1);
        if (var_r3 != 0) {
            var_r3 = CMatchUpRecipeSelect2P_ctor((void *) var_r3);
        }
        self->recipeSelect2P = (void *) var_r3;
        CMatchUpRecipeSelect2P_Load();
        goto block_6;
    }
    if (CMatchUpRecipeSelect2P_WaitLoad(temp_r0) != 0) {
        return 0;
    }
block_6:
    return 1;
}

/* 800F80B0 size 0x74 proven: state table entry, creates C3310 screen */
s32 CMatchUpTask_InitRecipeSelect4P(CMatchUpTask *self) {
    s32 var_r3;
    void *temp_r0;

    temp_r0 = self->recipeSelect4P;
    if (temp_r0 == NULL) {
        var_r3 = operator_new(0x107C, 1);
        if (var_r3 != 0) {
            var_r3 = CMatchUpRecipeSelect4P_ctor((void *) var_r3);
        }
        self->recipeSelect4P = (void *) var_r3;
        CMatchUpRecipeSelect4P_Load();
        goto block_6;
    }
    if (CMatchUpRecipeSelect4P_WaitLoad(temp_r0) != 0) {
        return 0;
    }
block_6:
    return 1;
}

/* 800F8124 size 0x74 proven: state table entry, creates C2300 screen */
s32 CMatchUpTask_InitRunnerSelect(CMatchUpTask *self) {
    s32 var_r3;
    void *temp_r0;

    temp_r0 = self->runnerSelect;
    if (temp_r0 == NULL) {
        var_r3 = operator_new(0x3E4, 1);
        if (var_r3 != 0) {
            var_r3 = CMatchUpRunnerSelect_ctor((void *) var_r3);
        }
        self->runnerSelect = (void *) var_r3;
        CMatchUpRunnerSelect_Load();
        goto block_6;
    }
    if (CMatchUpRunnerSelect_WaitLoad(temp_r0) != 0) {
        return 0;
    }
block_6:
    return 1;
}

/* 800F8198 size 0x74 proven: state table entry, creates C6000 screen */
s32 CMatchUpTask_InitRaceSettings(CMatchUpTask *self) {
    s32 var_r3;
    void *temp_r0;

    temp_r0 = self->raceSettings;
    if (temp_r0 == NULL) {
        var_r3 = operator_new(0x1DC, 1);
        if (var_r3 != 0) {
            var_r3 = CMatchUpRaceSettings_ctor((void *) var_r3);
        }
        self->raceSettings = (void *) var_r3;
        CMatchUpRaceSettings_Load();
        goto block_6;
    }
    if (CMatchUpRaceSettings_WaitLoad(temp_r0) != 0) {
        return 0;
    }
block_6:
    return 1;
}

/* 800F820C size 0x74 proven: state table entry, creates C5000 screen */
s32 CMatchUpTask_InitOpponentSelect(CMatchUpTask *self) {
    s32 var_r3;
    void *temp_r0;

    temp_r0 = self->opponentSelect;
    if (temp_r0 == NULL) {
        var_r3 = operator_new(0x558, 1);
        if (var_r3 != 0) {
            var_r3 = CMatchUpOpponentSelect_ctor((void *) var_r3);
        }
        self->opponentSelect = (void *) var_r3;
        CMatchUpOpponentSelect_Load();
        goto block_6;
    }
    if (CMatchUpOpponentSelect_WaitLoad(temp_r0) != 0) {
        return 0;
    }
block_6:
    return 1;
}
