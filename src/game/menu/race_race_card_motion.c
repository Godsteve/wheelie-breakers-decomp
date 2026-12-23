/* game/menu/race_race_card_motion.c  0x800E19C8-0x800E1B3C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *AnmSet_dtor(void *arg0, s32 arg1);
void CRaceCardMotion_SetData(s32 *arg0, s32 arg1);
void CRaceCardMotion_SetParam(void *arg0, s32 arg1);
void CRaceCardMotion_Stop(void *arg0);
void *CRaceCardMotion_ctor(void *arg0);
void *CRaceCardMotion_dtor(void *arg0, s32 arg1);
s32 *Effect_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
M2C_UNK Mtx34_ctor(s32);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800E19C8 size 0x58 guess: object inside racer (ctor called from 80032188) | live: ran only where expected */
void *CRaceCardMotion_ctor(void *arg0) {
    Mtx34_ctor(arg0 + 0x18);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x5D) = 0;
    M2C_FIELD(arg0, s8 *, 0x5C) = 0;
    M2C_FIELD(arg0, s8 *, 0x70) = 0;
    return arg0;
}

/* 800E1A20 size 0xCC tested: frees two effects, model and anim | live: 32 calls from RacerDuel_dtor when the race is left (4 for each of 8 racers), the objects tested before, delete flag 1 */
void *CRaceCardMotion_dtor(void *arg0, s32 arg1) {
    s32 *temp_r3;
    s32 *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, s32 **, 8);
        if (temp_r3 != NULL) {
            Effect_dtor(temp_r3, 1);
            M2C_FIELD(arg0, s32 **, 8) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, s32 **, 0xC);
        if (temp_r3_2 != NULL) {
            Effect_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, s32 **, 0xC) = NULL;
        }
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x10);
        if (temp_r3_3 != NULL) {
            Model_dtor(temp_r3_3, 1);
            M2C_FIELD(arg0, void **, 0x10) = NULL;
        }
        temp_r3_4 = M2C_FIELD(arg0, void **, 0x14);
        if (temp_r3_4 != NULL) {
            AnmSet_dtor(temp_r3_4, 1);
            M2C_FIELD(arg0, void **, 0x14) = NULL;
        }
        Mtx34_dtor((s32) (arg0 + 0x18), -1);
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 800E1AEC size 0x8 guess: stores data owner at +0 | live: ran only where expected */
void CRaceCardMotion_SetData(s32 *arg0, s32 arg1) {
    *arg0 = arg1;
}

/* 800E1AF4 size 0x48 tested: stops current one and stores parameter record at +4 | live: record pointer +4 changes to the argument and the running effect is removed first (+8/+c become 0); a record used by another racer gave the  */
void CRaceCardMotion_SetParam(void *arg0, s32 arg1) {
    if ((s32) M2C_FIELD(arg0, s32 *, 4) != 0) {
        CRaceCardMotion_Stop(arg0);
    }
    M2C_FIELD(arg0, s32 *, 4) = arg1;
}
