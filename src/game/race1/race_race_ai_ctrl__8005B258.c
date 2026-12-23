/* game/race1/race_race_ai_ctrl__8005B258.c: CRaceBikeCtrlBase_ctor. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 8005B258 size 0x18 proven: stores vtable 80268300 whose RTTI name is CRaceBikeCtrlBase */
#include "wb/race1.h"

typedef struct CRaceBikeCtrlBaseEx {
    /* 0x0 */ void **vtable;
    /* 0x4 */ u8 unk4[0x4];
    /* 0x8 */ s16 disabledButtons;
} CRaceBikeCtrlBaseEx;
extern void *CRaceBikeCtrlBase_vtable[];

/* Constructor of the base class of all bike controllers. No button is locked at first. */
CRaceBikeCtrlBaseEx *CRaceBikeCtrlBase_ctor(CRaceBikeCtrlBaseEx *self) {
    self->vtable = CRaceBikeCtrlBase_vtable;
    self->disabledButtons = 0;
    return self;
}
