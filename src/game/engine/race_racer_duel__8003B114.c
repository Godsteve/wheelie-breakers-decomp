/* game/engine/race_racer_duel__8003B114.c: RacerDuel_UpdateLogHud. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003B114 size 0x1DC tested: shows log entries | live: off: logged card gives no face, on: it comes */
#include "wb/engine.h"

typedef struct RaceHud { void *unk0; void *cardHuds[8]; } RaceHud;
typedef struct DuelNoticeView {
    u8 unk0[0x2E8];
    /* 0x2E8 */ s16 state; /* 0 idle, 1 opening, 2 shown, 3 closing */
    /* 0x2EA */ s16 timer;
    u8 unk2EC[0x16C];
    /* 0x458 */ s32 cutinKind;
    u8 unk45C[0xC];
    /* 0x468 */ s32 requestKind;
    /* 0x46C */ s32 requestRacer;
    /* 0x470 */ s32 requestVoice;
} DuelNoticeView;
s32 RaceCardHud_IsNoticeStateEnd(void *hud, s32 notice);
void RaceCardHud_SetNoticeState(void *hud, s32 notice, s32 state);
void RaceCardHud_SetNoticeCard(void *hud, s32 notice, s32 card);

/* Shows the cards that hit the player, one after the other. Each card slides in, stays and slides out. */
void RacerDuel_UpdateLogHud(RacerDuel *self, RaceHud *raceHud) {
    DuelNoticeView *notice = (DuelNoticeView *)self;
    void *hud = raceHud->cardHuds[self->racer->index];
    s32 ready = 0;
    s32 i;

    switch (notice->state) {
    /* State 0: nothing is shown. */
    case 0:
        ready = 1;
        break;
    /* 1: sliding in; then it stays for 20 frames. */
    case 1:
        if (RaceCardHud_IsNoticeStateEnd(hud, 0)) {
            notice->timer = 20;
            notice->state = 2;
        }
        break;
    /* 2: waiting; it ends early when another card is in the list. */
    case 2:
        notice->timer--;
        if (notice->timer <= 0 || self->logCount > 0) {
            notice->state = 3;
            RaceCardHud_SetNoticeState(hud, 0, 2);
        }
        break;
    /* 3: sliding out. */
    case 3:
        if (RaceCardHud_IsNoticeStateEnd(hud, 0)) {
            ready = 1;
            notice->state = 0;
        }
        break;
    }
    /* Show the oldest card of the list. */
    if (ready && self->logCount > 0) {
        s32 source;
        s32 voice;

        RaceCardHud_SetNoticeCard(hud, 0, self->logCards[0]);
        RaceCardHud_SetNoticeState(hud, 0, 1);
        notice->state = 1;
        voice = self->logTypes[0];
        source = self->logSources[0];
        /* Also ask for the picture of the racer who played it, unless something more important is shown. */
        if (notice->cutinKind != 2 && notice->requestKind < 1) {
            notice->requestRacer = source;
            notice->requestKind = 1;
            notice->requestVoice = voice;
        }
        self->logCount--;
        /* Move the rest of the list up. */
        for (i = 0; i < self->logCount; i++) {
            self->logCards[i] = self->logCards[i + 1];
            self->logSources[i] = self->logSources[i + 1];
            self->logTypes[i] = self->logTypes[i + 1];
        }
        self->logCards[self->logCount] = -1;
        self->logSources[self->logCount] = -1;
    }
}
