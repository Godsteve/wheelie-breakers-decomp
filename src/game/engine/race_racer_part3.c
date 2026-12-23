/* game/engine/race_racer_part3.c  0x800277F4-0x80027974. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CRaceBikeCtrlBase_CallReset(void **arg0);
void CRaceTutorialCtrl_Empty(void);
s32 **CRaceTutorialCtrl_ctor(s32 **arg0);
void RacerDuel_SetOwner(RacerDuel *self, s32 arg1, void *arg2);
RacerDuel *RacerDuel_ctor(RacerDuel *self);
void Racer_InitDuel(Racer *self, s16 *arg1);
void Racer_SetRaceManager(Racer *self, s32 arg1);
void Racer_SetRaceVoice(Racer *self, s32 arg1);
void Racer_SetTutorialControl(Racer *self, s32 arg1);
s32 operator_new(s32 arg0, s32 arg1);

/* 800277F4 size 0x84 proven: allocates RacerDuel (0x490) at +10 and sets its owner data */
void Racer_InitDuel(Racer *self, s16 *arg1) {
    s32 var_r3;
    void *temp_r3;

    var_r3 = operator_new(0x490, 1);
    if (var_r3 != 0) {
        var_r3 = RacerDuel_ctor((RacerDuel *) var_r3);
    }
    self->duel = (RacerDuel *) var_r3;
    RacerDuel_SetOwner((RacerDuel *) var_r3, (s32) arg1, self);
    temp_r3 = self->monster;
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, RacerDuel **, 0x28) = (RacerDuel *) self->duel;
    }
    self->duel->resource = self->resource;
    M2C_FIELD(self, s32 *, 0x34) = (s32) *arg1;
}

/* 80027878 size 0x4C proven: stores 24 and forwards to RacerDuel */
void Racer_SetRaceManager(Racer *self, s32 arg1) {
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r5;

    temp_r5 = self->playerCtrl;
    self->raceManager = (RaceManager *) arg1;
    if (temp_r5 != NULL) {
        M2C_FIELD(temp_r5, s32 *, 4) = arg1;
    }
    temp_r4 = self->aiCtrl;
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, RaceManager **, 4) = (RaceManager *) self->raceManager;
    }
    self->duel->raceManager = self->raceManager;
    temp_r4_2 = self->monster;
    if (temp_r4_2 != NULL) {
        M2C_FIELD(temp_r4_2, RaceManager **, 0x24) = (RaceManager *) self->raceManager;
    }
}

/* 800278C4 size 0x10 likely: stores 1C and RacerDuel +4, object 800A3908 | live: not reached */
void Racer_SetRaceVoice(Racer *self, s32 arg1) {
    self->telop = (void *) arg1;
    self->duel->telop = (void *) arg1;
}

/* 800278D4 size 0xA0 proven: creates CRaceTutorialCtrl and makes it active */
void Racer_SetTutorialControl(Racer *self, s32 arg1) {
    s32 var_r3;

    if ((void *) self->tutorialCtrl == NULL) {
        var_r3 = operator_new(0x10, 1);
        if (var_r3 != 0) {
            var_r3 = CRaceTutorialCtrl_ctor((s32 **) var_r3);
        }
        self->tutorialCtrl = (void *) var_r3;
        CRaceTutorialCtrl_Empty();
        CRaceBikeCtrlBase_CallReset((void **) self->tutorialCtrl);
        M2C_FIELD(self->tutorialCtrl, RaceManager **, 4) = (RaceManager *) self->raceManager;
        self->controller = self->tutorialCtrl;
    }
    if (arg1 != 0) {
        M2C_FIELD(self->tutorialCtrl, s32 *, 0xC) = 1;
        return;
    }
    M2C_FIELD(self->tutorialCtrl, s32 *, 0xC) = 0;
}
