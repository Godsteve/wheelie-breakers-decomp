/* game/race1/race_race_manager_2__80047C58.c: RaceManager_UpdateCommentary. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80047C58 size 0x668 tested: picks commentary lines from race order changes and events | live: off: no navigator request when the human takes the lead */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct RacerView {
    u8 unk0[0x438];
    RaceVec3 velocity;   /* 0x438 */
    u8 unk444[0x124];
    u8 unk568;
    u8 unk569[0x3F];
    s16 unk5A8;
} RacerView;
typedef struct CommentaryView {
    s32 *setup;               /* first word: mode */
    u8 unk4[4];
    RacerView *racers[8];     /* 0x8 */
    void *stage;
    void *ranking;            /* 0x2C */
    u8 unk30[0x18];
    void *voice;              /* 0x48 */
    u8 unk4C[0x7C];
    s32 state;                /* 0xC8 */
    u8 unkCC[0x10];
    s32 racerCount;           /* 0xDC */
    u8 unkE0[0xC];
    s32 humanCount;           /* 0xEC */
    u8 unkF0[0x22C];
    s32 leadCommentDelay;     /* 0x31C */
    u8 unk320[0xC];
    s32 closeTimer[4][8];     /* 0x32C [player][racer] frames side by side */
    s32 lastRank[8];          /* 0x3AC */
    s32 rankHoldTimer[4];     /* 0x3CC frames since the last change of rank */
    s16 lastRival[4];         /* 0x3DC racer swapped places with last */
    s16 duelCommentWait;      /* 0x3E4 */
    u8 ledOnce[4];            /* 0x3E6 */
    u8 unk3EA[2];
    s32 breakawayLap[4];      /* 0x3EC lap of the last breakaway comment */
    s32 topCommentWait;       /* 0x3FC */
    u8 unk400[0x18];
    u8 voiceEnabled;          /* 0x418 */
} CommentaryView;

s32 Racer_GetRank(void *racer);
u32 Racer_GetFlags(void *racer);
s16 Racer_GetLap(void *racer);
s32 Racer_GetRankAtLap(void *racer);
s32 Racer_GetTimer5A4(void *racer);
void Racer_ResetTimer5A4(void *racer);
s32 Racer_GetTimer520(void *racer);
void Racer_StopTimer520(void *racer);
f32 Vec3_Length(RaceVec3 *v);
f32 RaceRanking_GetTotalDistance(void *ranking, s32 racerNo);
s32 RaceRanking_GetRacerAtPlace(void *ranking, s32 place);
void RaceVoice_RequestNavi(void *voice, s16 a, s16 b, s16 c);

static inline f32 GetSpeed(RacerView *racer) {
    RaceVec3 velocity = racer->velocity;

    return Vec3_Length(&velocity);
}

/* Decides when the navigator comments on the race. */
void RaceManager_UpdateCommentary(CommentaryView *self) {
    RacerView *leader;
    s32 leaderRank;
    s32 i;

    if (!self->voiceEnabled) {
        return;
    }
    if (self->state != 6) {
        return;
    }
    leader = NULL;
    leaderRank = -1;
    {
        s32 i;

        for (i = 0; i < self->humanCount; i++) {
            s32 rank = Racer_GetRank(self->racers[i]);

            if (leaderRank < 0 || leaderRank > rank) {
                leader = self->racers[i];
                leaderRank = rank;
            }
        }
    }
    if (!self->voiceEnabled) {
        return;
    }
    if (!leader->unk568 || (Racer_GetFlags(leader) & 2)) {
        return;
    }
    if (leader != NULL && leaderRank < self->racerCount / 2 && leader->unk5A8 == 0) {
        if (GetSpeed(leader) < 5.0f) {
            {
                s32 i;

                for (i = 0; i < self->humanCount; i++) {
                    Racer_ResetTimer5A4(self->racers[i]);
                }
            }
        } else if (Racer_GetTimer5A4(leader) >= self->leadCommentDelay) {
            RaceVoice_RequestNavi(self->voice, 16, 1, -1);
            self->leadCommentDelay = 2100;
            {
                s32 i;

                for (i = 0; i < self->humanCount; i++) {
                    Racer_ResetTimer5A4(self->racers[i]);
                }
            }
        }
    }
    if (self->duelCommentWait > 0) {
        self->duelCommentWait--;
    }
    if (*self->setup == 0) {
        s32 requested = 0;

        {
            s32 i;

            for (i = 0; i < self->humanCount; i++) {
                f32 distance = RaceRanking_GetTotalDistance(self->ranking, i);
                s32 j;
            f32 speed = GetSpeed(self->racers[i]);
                s32 lap;
                s32 rank;

                for (j = 0; j < self->racerCount; j++) {
                    if (i != j) {
                        f32 otherSpeed = GetSpeed(self->racers[j]);
                        f32 otherDistance = RaceRanking_GetTotalDistance(self->ranking, j);

                        if (__fabsf(otherDistance - distance) < 15.0f && speed > 1.0f && otherSpeed > 1.0f) {
                            s32 trigger = 0;

                            self->closeTimer[i][j]++;
                            if (self->closeTimer[i][j] > 3300) {
                                self->closeTimer[i][j] = 900;
                                trigger = 1;
                            } else if (self->closeTimer[i][j] == 900) {
                                trigger = 1;
                            }
                            if (trigger && self->duelCommentWait == 0) {
                                RaceVoice_RequestNavi(self->voice, 16, 0, -1);
                                requested = 1;
                                break;
                            }
                        } else {
                            self->closeTimer[i][j] = 0;
                        }
                    }
                }
                lap = Racer_GetLap(self->racers[i]);
                rank = Racer_GetRank(self->racers[i]);
                if (lap >= 2) {
                    if (rank != self->lastRank[i]) {
                        s16 rival;

                        if (rank > self->lastRank[i]) {
                            rival = RaceRanking_GetRacerAtPlace(self->ranking, rank - 1);
                        } else {
                            rival = RaceRanking_GetRacerAtPlace(self->ranking, rank + 1);
                        }
                        if (self->lastRival[i] == -1) {
                            self->rankHoldTimer[i] = 0;
                            self->lastRival[i] = rival;
                        } else if (rival == self->lastRival[i]) {
                            if (self->rankHoldTimer[i] < 600 && self->duelCommentWait == 0) {
                                RaceVoice_RequestNavi(self->voice, 16, 0, -1);
                                requested = 1;
                            }
                        } else {
                            self->rankHoldTimer[i] = 0;
                            self->lastRival[i] = rival;
                        }
                    } else {
                        self->rankHoldTimer[i]++;
                    }
                } else {
                    self->rankHoldTimer[i] = 0;
                    self->lastRival[i] = -1;
                }
            }
        }
        if (requested) {
            {
                s32 i;
                s32 j;

                for (i = 0; i < self->humanCount; i++) {
                    for (j = 0; j < self->racerCount; j++) {
                        if (i != j) {
                            self->closeTimer[i][j] = 900;
                        }
                    }
                    self->rankHoldTimer[i] = 0;
                    self->lastRival[i] = -1;
                }
            }
            self->duelCommentWait = 1200;
        }
    }
    if (self->topCommentWait > 0) {
        self->topCommentWait--;
    }
    {
        s32 i;

        for (i = 0; i < self->humanCount; i++) {
            if (Racer_GetRank(self->racers[i]) == 0 && self->lastRank[i] != 0) {
                s32 request = 0;
                s32 timer;

                if (!self->ledOnce[i]) {
                    request = 1;
                }
                timer = Racer_GetTimer520(self->racers[i]);
                if (timer >= 0 && timer < 300) {
                    request = 1;
                    Racer_StopTimer520(self->racers[i]);
                }
                if (Racer_GetRankAtLap(self->racers[i]) >= 2 && self->breakawayLap[i] != Racer_GetLap(self->racers[i])) {
                    s32 second = RaceRanking_GetRacerAtPlace(self->ranking, 1);

                    if (second >= 0 && second < self->racerCount) {
                        f32 secondSpeed = GetSpeed(self->racers[second]);

                        if (secondSpeed - GetSpeed(self->racers[i]) > 5.55f) {
                            request = 1;
                            self->breakawayLap[i] = Racer_GetLap(self->racers[i]);
                        }
                    }
                }
                if (request && self->topCommentWait <= 0) {
                    RaceVoice_RequestNavi(self->voice, 16, 3, -1);
                }
                self->ledOnce[i] = 1;
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < self->racerCount; i++) {
            self->lastRank[i] = Racer_GetRank(self->racers[i]);
        }
    }
}
