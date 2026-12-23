/* game/race1/race_race_manager_2_part12.c  0x800482C0-0x800486BC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void RaceManager_SetHudCardNo(RaceManager *self, s32 arg1, s32 arg2);
void RaceManager_SetHudHandFlag(RaceManager *self, s32 racerNo, s32 slot, s32 flag);
void RaceManager_SetHudSetCardFlag(RaceManager *self, s32 racerNo, s32 slot, s32 flag);
void RaceManager_SetHudStatusFlag14C(RaceManager *self, s32 arg1, s32 arg2);
void RaceManager_SetHudStatusFlag16C(RaceManager *self, s32 arg1, s32 arg2);

/* 800482C0 size 0x30 tested: sets a bit in the racer status word at +0x14C | live: mid.s01, 9 s: bits 4,9,12,16,20,24,26 come in +0x14C; off alone: none, +0x16C unchanged */
void RaceManager_SetHudStatusFlag14C(RaceManager *self, s32 arg1, s32 arg2) {
    if ((arg2 >= 0) && (arg2 < 0x1B)) {
        self->hudFlagsA[arg1] |= 1 << arg2;
    }
}

/* 800482F0 size 0x30 tested: sets a bit in the racer status word at +0x16C | live: mid.s01, 9 s: bits 1,3,12,22 come in +0x16C; off alone: none, +0x14C unchanged */
void RaceManager_SetHudStatusFlag16C(RaceManager *self, s32 arg1, s32 arg2) {
    if ((arg2 >= 0) && (arg2 < 0x1B)) {
        self->hudFlagsB[arg1] |= 1 << arg2;
    }
}

/* 80048320 size 0x38 likely: sets bits in the three set-card slots +0x18C | live: ran only where expected */
/* Marks a set trap of a racer for the display. flag is a bit number, 0 or 1. */
void RaceManager_SetHudSetCardFlag(RaceManager *self, s32 racerNo, s32 slot, s32 flag) {
    if (flag >= 0 && flag < 2) {
        self->hudSetCard[racerNo][slot] |= 1 << flag;
    }
}

/* 80048358 size 0x38 likely: sets bits in the six hand slots +0x1EC | live: ran only where expected */
/* Marks a hand card of a racer for the display. flag is a bit number, 0 or 1. */
void RaceManager_SetHudHandFlag(RaceManager *self, s32 racerNo, s32 slot, s32 flag) {
    if (flag >= 0 && flag < 2) {
        self->hudHand[racerNo][slot] |= 1 << flag;
    }
}

/* 80048390 size 0x10 tested: live test: All three callers (trap, summon, magic) pass the number of the card just used. Live: the values were card numbers and can differ from the monster on the field (57 for a racer whose monster  */
void RaceManager_SetHudCardNo(RaceManager *self, s32 arg1, s32 arg2) {
    self->hudValue[arg1] = arg2;
}

/* 800483A0 size 0x1AC tested: sends the collected status bits to the HUD and clears them | live: off: no status words */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
void RacerStatusHud_SetRacerStatusIcon(void *hud, s32 racerNo, s32 icon);
void RacerStatusHud_SetMonsterStatusIcon(void *hud, s32 racerNo, s32 icon);
void RacerStatusHud_SetSetCardIcon(void *hud, s32 racerNo, s32 slot, s32 icon);
void RacerStatusHud_SetHandCardIcon(void *hud, s32 racerNo, s32 slot, s32 icon);
void RacerStatusHud_SetUsedCard(void *hud, s32 racerNo, s32 frame);
static inline void *GetStatusHud(RaceHud *hud) {
    return hud->racerStatus;
}

/* Sends the icon requests collected this frame to the racer status list and clears them. */
void RaceManager_FlushHudStatus(RaceManager *self) {
    void *hud = GetStatusHud(self->hud);
    s32 racerCount = self->racerCount;
    s32 i;

    for (i = 0; i < racerCount; i++) {
        s32 k;
        s32 j;

        for (s32 bit = 0; bit < 27; bit++) {
            if ((1 << bit) & self->hudFlagsA[i]) {
                RacerStatusHud_SetRacerStatusIcon(hud, i, bit);
            }
            if ((1 << bit) & self->hudFlagsB[i]) {
                RacerStatusHud_SetMonsterStatusIcon(hud, i, bit);
            }
        }
        for (s32 j = 0; j < 3; j++) {
            for (s32 k = 0; k < 2; k++) {
                if ((1 << k) & self->hudSetCard[i][j]) {
                    RacerStatusHud_SetSetCardIcon(hud, i, j, k);
                }
            }
        }
        for (j = 0; j < 6; j++) {
            for (k = 0; k < 2; k++) {
                if ((1 << k) & self->hudHand[i][j]) {
                    RacerStatusHud_SetHandCardIcon(hud, i, j, k);
                }
            }
        }
        RacerStatusHud_SetUsedCard(hud, i, self->hudValue[i]);
    }
    for (i = 0; i < racerCount; i++) {
        self->hudFlagsA[i] = 0;
        self->hudFlagsB[i] = 0;
        for (s32 j = 0; j < 3; j++) {
            self->hudSetCard[i][j] = 0;
        }
        for (s32 j = 0; j < 6; j++) {
            self->hudHand[i][j] = 0;
        }
    }
}
}
#pragma cplusplus reset
#pragma pop

/* 8004854C size 0x170 tested: compares goal distance and tells the commentary object | live: voice+0x1E7 becomes 1 about 5 to 7 s before the goal, 0 after it */
/* one entry of racers seen from the start of RaceManager */
typedef struct RacerEntryView {
    u8 unk0[0x8];
    /* 0x8 */ void *racer;
} RacerEntryView;
typedef struct RacerView {
    u8 unk0[0x438];
    /* 0x438 */ RaceVec3 velocity;
} RacerView;
typedef struct RaceVoiceView {
    u8 unk0[0x1E7];
    /* 0x1E7 */ u8 nearGoal;
} RaceVoiceView;
f32 Stage_GetCourseLength(Stage *stage);
s16 Racer_GetLap(void *racer);
u32 Racer_GetFlags(void *racer);
f32 RaceRanking_GetTotalDistance(RaceRanking *ranking, s32 racerNo);
f32 Vec3_Length(const RaceVec3 *v);

/* Finds out whether a human player is about to finish, which means less than five seconds before the goal of
 * the last lap. The voices use this. */
void RaceManager_CheckNearGoal(RaceManager *self) {
    f32 raceLength;
    RacerEntryView *entry;
    s32 nearGoal = 0;
    s32 i;
    s32 lap;
    RacerView *racer;

    raceLength = Stage_GetCourseLength(self->stage);
    /* One lap more than driven, because the total distance also counts the part before the first lap. */
    raceLength = (self->setup->lapCount + 1) * raceLength;
    for (i = 0, entry = (RacerEntryView *)self; i < self->humanCount; entry = (RacerEntryView *)((u8 *)entry + 4), i++) {
        racer = entry->racer;
        lap = Racer_GetLap(racer);
        /* Last lap, and not finished (2), down (4) or driving the wrong way (0x80). */
        if (lap == self->setup->lapCount - 1 && !(Racer_GetFlags(racer) & 0x86)) {
            f32 remaining = raceLength - RaceRanking_GetTotalDistance(self->ranking, i);
            RaceVec3 velocity = racer->velocity;
            /* Time left = distance divided by 90 % of the speed now. */
            f32 speed = 0.9f * Vec3_Length(&velocity);

            if (speed > 1.0f && remaining / speed < 5.0f) {
                nearGoal = 1;
                break;
            }
        }
    }
    ((RaceVoiceView *)self->voice)->nearGoal = nearGoal;
}
