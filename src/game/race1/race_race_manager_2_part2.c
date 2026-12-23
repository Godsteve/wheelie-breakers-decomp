/* game/race1/race_race_manager_2_part2.c  0x80040E04-0x80040F70. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void RaceManager_CheckTrapsOfOthers(RaceManager *self, s32 trigger, s32 value, s32 racerNo);
void *RaceManager_FindFreeShot(RaceManager *self);
s32 RaceManager_GetActiveShot(RaceManager *self, s32 arg1);
s32 RaceManager_NextSerial(RaceManager *self);
void RacerDuel_CheckTraps(void *duel, s32 trigger, s32 value, s32 racerNo);
s32 Racer_GetDuel(void *arg0);
s32 Shot_IsFree(void *arg0);

/* 80040E04 size 0x74 tested: loops over all other racers and calls 80034EC0 on their duel object | live: presum: 3 summons give 24 RacerDuel_CheckTraps; off: 3, the 21 of the other racers vanish, effects unchanged */
/* Lets the set traps of all other racers react to an event caused by racerNo. */
void RaceManager_CheckTrapsOfOthers(RaceManager *self, s32 trigger, s32 value, s32 racerNo) {
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        if (racerNo != i) {
            RacerDuel_CheckTraps(Racer_GetDuel(self->racers[i]), trigger, value, racerNo);
        }
    }
}

/* 80040E78 size 0x78 tested: scans the Shot pool at +0x44 (50 x 0x140) for an unused entry | live: off: no shot appears and no Shot_SetOwner call */
/* the first of the 50 shots that is not in use, NULL when all are flying */
void *RaceManager_FindFreeShot(RaceManager *self) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (Shot_IsFree(self->shots + i * 0x140)) {
            return self->shots + i * 0x140;
        }
    }
    return NULL;
}

/* 80040EF0 size 0x68 likely: returns pool entry i of +0x44 only when it is in use | live: ran only where expected */
s32 RaceManager_GetActiveShot(RaceManager *self, s32 arg1) {
    s32 temp_r31;

    if ((arg1 >= 0) && (arg1 < 0x32)) {
        temp_r31 = arg1 * 0x140;
        if (Shot_IsFree(self->shots + temp_r31) == 0) {
            return (s32) (self->shots + temp_r31);
        }
    }
    return 0;
}

/* 80040F58 size 0x18 tested: increments and returns counter +0xC4 | live: +0xC4 goes 0 to 1 with one attack */
/* Returns a new running number each time. */
s32 RaceManager_NextSerial(RaceManager *self) {
    return self->serial++;
}
