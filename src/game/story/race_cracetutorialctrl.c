/* game/story/race_cracetutorialctrl.c  0x800C5BB4-0x800C5D1C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *CRaceBikeCtrlBase_ctor(void *self);
s32 CRaceBikeCtrlBase_dtor(s32 arg0, s32 arg1);
void CRaceTutorialCtrl_Empty(void);
void CRaceTutorialCtrl_Reset(CRaceTutorialCtrl *self);
CRaceTutorialCtrl *CRaceTutorialCtrl_ctor(CRaceTutorialCtrl *self);
s32 CRaceTutorialCtrl_dtor(CRaceTutorialCtrl *self, s32 arg1);
extern s32 CRaceTutorialCtrl_vtable[];
void __dl__FPv(s32 arg0);

/* 800C5BB4 size 0x3C proven: installs RTTI vtable 8026F078 */
/* Constructor of the controller that drives the other bike in the tutorial. It is the plain bike controller
 * with its own function table. */
CRaceTutorialCtrl *CRaceTutorialCtrl_ctor(CRaceTutorialCtrl *self) {
    CRaceBikeCtrlBase_ctor(self);
    self->vtable = CRaceTutorialCtrl_vtable;
    return self;
}

/* 800C5BF0 size 0x58 tested: frees itself, base dtor | live: off: one base destructor call fewer; called with the object the ctor made */
s32 CRaceTutorialCtrl_dtor(CRaceTutorialCtrl *self, s32 arg1) {
    if (self != NULL) {
        CRaceBikeCtrlBase_dtor((s32) self, 0);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}

/* 800C5C48 size 0x4 proven: empty function */
void CRaceTutorialCtrl_Empty(void) {

}

/* 800C5C4C size 0x10 tested: virtual call of slot 8, called from 800278D4 | live: off: CRaceTutorialCtrl_Reset is not called */
#pragma cplusplus on

class RaceBikeCtrlBase {
public:
    virtual void reset();
};

/* Calls the virtual reset function of a bike controller. */
extern "C" void CRaceBikeCtrlBase_CallReset(RaceBikeCtrlBase *self) {
    self->reset();
}
#pragma cplusplus reset

/* 800C5C5C size 0xC proven: vtable slot 8 */
void CRaceTutorialCtrl_Reset(CRaceTutorialCtrl *self) {
    self->mode = 0;
}

/* 800C5C68 size 0xB4 proven: vtable slot C */
typedef struct RacerInput {
    f32 throttle; /* 0x0 */
    f32 steer;    /* 0x4 */
    f32 wheelie;  /* 0x8 */
    u8 buttons;   /* 0xC */
} RacerInput;
s32 Racer_IsControllable(void *racer);
void Racer_SetInput(void *racer, RacerInput *input);
void *RaceManager_GetRacer(void *manager, s32 index);
void *Racer_GetDuel(void *racer);
void RacerDuel_UseHandCard(void *duel, s32 slot, s32 force);

/* Drives a bike in the tutorial. It gives no gas and does not steer; in mode 1 it plays its first hand card as
 * soon as the player has a set card. */
void CRaceTutorialCtrl_Update(CRaceTutorialCtrl *self, void *racer, void *duel) {
    RacerInput input;

    /* No input at all: the bike stands still. */
    input.steer = 0.0f;
    input.buttons = 0;
    input.wheelie = 0.0f;
    input.throttle = 0.0f;
    /* The answer is not used. */
    Racer_IsControllable(racer);
    Racer_SetInput(racer, &input);
    switch (self->mode) {
    case 1:
        /* +CA is the number of set cards of racer 0 (the player), +86 the number of cards in the hand of this racer. */
        if (M2C_FIELD(Racer_GetDuel(RaceManager_GetRacer(self->raceManager, 0)), s16 *, 0xCA) > 0 && M2C_FIELD(duel, s16 *, 0x86) > 0) {
            RacerDuel_UseHandCard(duel, 0, 0);
        }
        break;
    }
}
