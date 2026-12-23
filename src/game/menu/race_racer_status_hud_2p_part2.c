/* game/menu/race_racer_status_hud_2p_part2.c  0x801035C0-0x801036B4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void RacerStatusHud2P_Reset(void);

/* 801035C0 size 0x4 guess: empty, called by wrapper 8008C4AC | live: ran only where expected */
void RacerStatusHud2P_Reset(void) {

}

/* 801035C4 size 0xF0 proven: visible flag +118c and default values */
typedef struct StatusHud2P {
    /* 0x0 */ u8 unk0_[0x26C];
    /* 0x26C */ void *models[8];
    /* 0x28C */ u8 unk28C_[0xF00];
    /* 0x118C */ s32 isActive;
    /* 0x1190 */ s32 unk1190[8];
    /* 0x11B0 */ s32 racer[8];
    /* 0x11D0 */ s32 unk11D0[8];
    /* 0x11F0 */ s32 unk11F0[8];
    /* 0x1210 */ s32 unk1210[8];
    /* 0x1230 */ s32 unk1230[8];
    /* 0x1250 */ s32 unk1250[8];
    /* 0x1270 */ s32 unk1270[8];
    /* 0x1290 */ s32 unk1290[8];
    /* 0x12B0 */ s32 unk12B0[8];
    /* 0x12D0 */ s32 unk12D0[8];
    /* 0x12F0 */ s32 unk12F0[8];
    /* 0x1310 */ s32 unk1310[8];
    /* 0x1330 */ s32 unk1330[8];
    /* 0x1350 */ s32 unk1350[8];
    /* 0x1370 */ s32 unk1370[8];
    /* 0x1390 */ s32 unk1390[8];
    /* 0x13B0 */ s32 unk13B0[8];
    /* 0x13D0 */ s32 unk13D0[8];
    /* 0x13F0 */ s32 unk13F0[8];
    /* 0x1410 */ s32 unk1410[8];
    /* 0x1430 */ s32 unk1430[8];
    /* 0x1450 */ s32 unk1450[8];
    /* 0x1470 */ s32 unk1470[8][3];
    /* 0x14D0 */ s32 unk14D0[8][6];
    /* 0x1590 */ s32 unk1590[8];
} StatusHud2P;

void Model_RemoveAnimByKind(void *self, s32 option);

/* Puts the race status display (one or two views) in its start state: display on, each racer in his own place,
 * no label and no effect. A value of -1 or 0 means "nothing shown". */
void RacerStatusHud2P_Start(StatusHud2P *self) {
    s32 i;
    s32 j;

    self->isActive = 1;
    for (i = 0; i < 8; i++) {
        self->unk1190[i] = 0;
        /* unk1190 = racer is shown, racer = place on the screen */
        self->racer[i] = i;
        /* 1230 is the field monster and 1290 the result label; -1 = none */
        self->unk11D0[i] = 0;
        self->unk11F0[i] = 4;
        self->unk1210[i] = -1;
        self->unk1230[i] = -1;
        self->unk1250[i] = 0;
        self->unk1270[i] = 0;
        self->unk1290[i] = -1;
        /* 12B0 to 1450: states of the status effects */
        self->unk12B0[i] = 0;
        self->unk12D0[i] = 0;
        self->unk12F0[i] = 0;
        self->unk1310[i] = 0;
        self->unk1330[i] = 0;
        self->unk1350[i] = 0;
        self->unk1370[i] = 0;
        self->unk1390[i] = 0;
        self->unk13B0[i] = 0;
        self->unk13D0[i] = 0;
        self->unk13F0[i] = 0;
        self->unk1410[i] = 0;
        self->unk1430[i] = 0;
        self->unk1450[i] = 0;
        for (j = 0; j < 3; j++) {
            /* effects over the set cards and hand cards */
            self->unk1470[i][j] = 0;
        }
        for (j = 0; j < 6; j++) {
            self->unk14D0[i][j] = 0;
        }
        /* picture of the used card is off */
        self->unk1590[i] = 0;
        Model_RemoveAnimByKind(self->models[i], 0);
    }
}
