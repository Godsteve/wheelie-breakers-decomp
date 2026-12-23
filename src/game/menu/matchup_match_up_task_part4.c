/* game/menu/matchup_match_up_task_part4.c  0x800F92DC-0x800F9320. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK CMatchUpEntry_Draw(void *);
void CMatchUpOpponentSelect_Draw(void *arg0);
void CMatchUpRaceSettings_Draw(void *arg0);
void CMatchUpRecipeSelect2P_Draw(void *arg0);
void CMatchUpRecipeSelect4P_Draw(void *arg0);
void CMatchUpRunnerSelect_Draw(void *arg0);
void CMatchUpTask_DrawEntry(CMatchUpTask *self);
void CMatchUpTask_DrawOpponentSelect(CMatchUpTask *self);
void CMatchUpTask_DrawRaceSettings(CMatchUpTask *self);
void CMatchUpTask_DrawRecipeSelect2P(CMatchUpTask *self);
void CMatchUpTask_DrawRecipeSelect4P(CMatchUpTask *self);
void CMatchUpTask_DrawRunnerSelect(CMatchUpTask *self);

/* 800F92DC size 0x8 proven: state table entry */
void CMatchUpTask_DrawEntry(CMatchUpTask *self) {
    CMatchUpEntry_Draw(self->entry);
}

/* 800F92E4 size 0x14 proven: state table entry, virtual Draw of +20 */
#pragma cplusplus on
class Obj0 {
public:
    virtual void f08();
    virtual void f0C();
    virtual void f10();
};
extern "C" {


/* Draws the one player recipe select screen by calling its virtual function at slot 10. */
void CMatchUpTask_DrawRecipeSelect1P(CMatchUpTask *self) {
    void *screen;

    screen = (void *) (self->recipeSelect1P);
    ((Obj0 *) screen)->f10();
}
}
#pragma cplusplus reset

/* 800F92F8 size 0x8 proven: state table entry */
void CMatchUpTask_DrawRecipeSelect2P(CMatchUpTask *self) {
    CMatchUpRecipeSelect2P_Draw(self->recipeSelect2P);
}

/* 800F9300 size 0x8 proven: state table entry */
void CMatchUpTask_DrawRecipeSelect4P(CMatchUpTask *self) {
    CMatchUpRecipeSelect4P_Draw(self->recipeSelect4P);
}

/* 800F9308 size 0x8 proven: state table entry */
void CMatchUpTask_DrawRunnerSelect(CMatchUpTask *self) {
    CMatchUpRunnerSelect_Draw(self->runnerSelect);
}

/* 800F9310 size 0x8 proven: state table entry */
void CMatchUpTask_DrawRaceSettings(CMatchUpTask *self) {
    CMatchUpRaceSettings_Draw(self->raceSettings);
}

/* 800F9318 size 0x8 proven: state table entry */
void CMatchUpTask_DrawOpponentSelect(CMatchUpTask *self) {
    CMatchUpOpponentSelect_Draw(self->opponentSelect);
}
