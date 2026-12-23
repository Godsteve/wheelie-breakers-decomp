/* game/engine/race_racer_duel__8003B2F0.c: RacerDuel_UpdateCutIn. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003B2F0 size 0x240 tested: cut-in state 450-470 | live: off: requested cut-in does not come, on: face slides in and out */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct RaceHud { u8 unk0[0x98]; void *cutinHud; } RaceHud;
typedef struct DuelCutinView {
    u8 unk0[0x450];
    /* 0x450 */ s32 state; /* 0 idle, 1 slide in, 2 wait for the voice, 3 slide out */
    /* 0x454 */ s32 timer;
    /* 0x458 */ s32 kind;
    /* 0x45C */ s32 racer;
    /* 0x460 */ s32 voice;
    /* 0x464 */ s32 voiceTicket;
    /* 0x468 */ s32 requestKind;
    /* 0x46C */ s32 requestRacer;
    /* 0x470 */ s32 requestVoice;
} DuelCutinView;
s32 RaceManager_GetCharacterId(RaceManager *manager, s32 racer);
void RaceCutinHud_PlayCharacter(void *hud, s32 side, s32 character, s32 animation);
s32 RaceCutinHud_StepCharacter(void *hud, s32 side);
s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);
s32 RaceVoice_IsTicketActive(void *telop, s32 ticket);

static inline void StepCutIn(RacerDuel *self, RaceHud *raceHud) {
    DuelCutinView *cutin = (DuelCutinView *)self;
    void *hud;
    s32 animation;
    s32 done;


    hud = raceHud->cutinHud;
    if (cutin->requestKind != 0) {
        cutin->state = 1;
        cutin->kind = cutin->requestKind;
        cutin->racer = cutin->requestRacer;
        cutin->voice = cutin->requestVoice;
        animation = 1;
        if (cutin->kind == 2) {
            animation = 4;
        }
        RaceCutinHud_PlayCharacter(hud, self->racerIndex, RaceManager_GetCharacterId(self->raceManager, cutin->racer), animation);
        if (cutin->voice > 0) {
            if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                cutin->voiceTicket = RaceVoice_Request(self->telop, cutin->racer, cutin->voice, 1);
            } else {
                cutin->voiceTicket = 0;
            }
        } else {
            cutin->voiceTicket = 0;
        }
        cutin->requestKind = 0;
        cutin->requestVoice = -1;
    }
    switch (cutin->state) {
    case 1:
        if (RaceCutinHud_StepCharacter(hud, self->racerIndex)) {
            cutin->timer = 0;
            cutin->state = 2;
        }
        break;
    case 2:
        done = 0;
        cutin->timer++;
        if (cutin->voiceTicket != 0) {
            if ((!RaceVoice_IsTicketActive(self->telop, cutin->voiceTicket) && cutin->timer >= 10) || cutin->timer >= 120) {
                done = 1;
            }
        } else if (cutin->timer >= 10) {
            done = 1;
        }
        if (done) {
            cutin->state = 3;
            animation = 2;
            if (cutin->kind == 2) {
                animation = 5;
            }
            RaceCutinHud_PlayCharacter(hud, self->racerIndex, RaceManager_GetCharacterId(self->raceManager, cutin->racer), animation);
        }
        break;
    case 3:
        if (RaceCutinHud_StepCharacter(hud, self->racerIndex)) {
            cutin->state = 0;
            cutin->kind = 0;
        }
        break;
    }
}

/* Shows the picture of a racer (cut-in) on the screen of a human player. Not used from the third player on or
 * in races with more than two humans. */
void RacerDuel_UpdateCutIn(RacerDuel *self, RaceHud *raceHud) {
    if (self->racerIndex >= 2 || !self->hudEnabled || self->raceManager->humanCount > 2) {
        return;
    }
    {
        StepCutIn(self, raceHud);
    }
}
