/* game/race1/race_race_player_ctrl.c  0x800486BC-0x80048810. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void CRaceBikeCtrlBase_ctor(CRaceBikeCtrlBase *self);
void CRacePlayerCtrl_ApplyCardCommands(CRacePlayerCtrl *self, s32 arg1, void *arg2);
void CRacePlayerCtrl_ApplyDrive(CRacePlayerCtrl *self, s32 arg1, void *arg2, s32 arg3);
void CRacePlayerCtrl_Init(CRacePlayerCtrl *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void CRacePlayerCtrl_LockLookBack(CRacePlayerCtrl *self);
void CRacePlayerCtrl_ReadPad(CRacePlayerCtrl *self, void *arg1, u16 *arg2);
void CRacePlayerCtrl_Reset(CRacePlayerCtrl *self);
void CRacePlayerCtrl_SetReplay(CRacePlayerCtrl *self, s32 arg1);
void CRacePlayerCtrl_Update(CRacePlayerCtrl *self, s32 arg1, s32 arg2);
CRacePlayerCtrl *CRacePlayerCtrl_ctor(CRacePlayerCtrl *self);
extern void *CRacePlayerCtrl_vtable[];
extern s8 lbl_803B1F00;
extern s32 lbl_803B1F04;
extern s32 lbl_803B1F08;

/* 800486BC size 0x3C proven: stores vtable 802681A0 whose RTTI name is CRacePlayerCtrl */
/* Constructor of the controller for human players. */
CRacePlayerCtrl *CRacePlayerCtrl_ctor(CRacePlayerCtrl *self) {
    CRaceBikeCtrlBase_ctor((CRaceBikeCtrlBase *)self);
    self->vtable = CRacePlayerCtrl_vtable;
    return self;
}

/* 800486F8 size 0x34 likely: stores racer number, pad, replay flag and recorder | live: ran only where expected */
void CRacePlayerCtrl_Init(CRacePlayerCtrl *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg3 != 0) {
        self->replay = 1;
    } else {
        self->replay = 0;
    }
    self->racerNo = arg1;
    self->padNo = arg2;
    self->recorder = (ReplayRecorder *) arg4;
    lbl_803B1F08 = 0;
}

/* 8004872C size 0x2C proven: first virtual function in the CRacePlayerCtrl vtable, clears the timers */
void CRacePlayerCtrl_Reset(CRacePlayerCtrl *self) {
    M2C_FIELD(self, s32 *, 0x1C) = 0;
    lbl_803B1F00 = 1;
    lbl_803B1F04 = 0xA;
    self->timer20 = 0;
    self->timer22 = 0;
    self->unk24[0] = 1;
    self->accelLocked = 0;
}

/* 80048758 size 0x8C proven: second virtual function in the CRacePlayerCtrl vtable, reads and applies input */
void CRacePlayerCtrl_Update(CRacePlayerCtrl *self, s32 arg1, s32 arg2) {
    M2C_UNK spC;
    u16 sp8;

    sp8 = 0;
    CRacePlayerCtrl_ReadPad(self, &spC, &sp8);
    CRacePlayerCtrl_ApplyDrive(self, arg1, &spC, (s32) sp8);
    if (arg2 != 0) {
        CRacePlayerCtrl_ApplyCardCommands(self, arg2, &spC);
    }
    lbl_803B1F08 += 1;
}

/* 800487E4 size 0x20 tested: stores the replay flag +0xC | live: Replay with b held: normal, pad has no effect (+0xC=1); off, +0xC=0 and the pad drives the bike away */
void CRacePlayerCtrl_SetReplay(CRacePlayerCtrl *self, s32 arg1) {
    if (arg1 != 0) {
        self->replay = 1;
        return;
    }
    self->replay = 0;
}

/* 80048804 size 0xC tested: live test: Code: the flag only suppresses the button that sets racer flag 0x1000 (look back); the accelerator is read separately. Live with l2 held and +25 written again and again: no look-back in 354 */
void CRacePlayerCtrl_LockLookBack(CRacePlayerCtrl *self) {
    self->accelLocked = 1;
}
