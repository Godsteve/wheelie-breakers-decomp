/* game/engine/race_racer_duel__8003A6E8.c: RacerDuel_UpdateMessageHud. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003A6E8 size 0x5A8 proven: plays queued messages 3F0 and 400 on HUD object 44[index] */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct RaceHud {
    u8 unk0[0x44];
    void *noticeHuds[8]; /* 0x44 */
    void *statusHuds[8]; /* 0x64 */
} RaceHud;
void RaceNoticeHud_SetState(void *hud, s32 state);
void RaceStatusHud_SetMessage(void *hud, s32 icon, s32 on);

/* Shows messages on the player's screen: the result at the end of the race, notices such as "Wrong Way", and
 * the small lines for harmful effects. The number after each notice state switches that notice off. */
void RacerDuel_UpdateMessageHud(RacerDuel *self, RaceHud *raceHud) {
    void *hud;
    s16 finishState;

    /* Wait while the countdown notice is still on the display (hudStarted). */
    if (self->raceManager->hudStarted) {
        return;
    }
    hud = raceHud->noticeHuds[self->racerIndex];
    finishState = self->racer->finishState;
    /* The race is over for this racer. Show once: 1 goal, 2 victory, 3 defeat, 4 retired, 5 time up. */
    if (finishState != 0) {
        if (!self->finishMessageShown) {
            if (finishState == 1) {
                RaceNoticeHud_SetState(hud, 2);
            } else if (finishState == 2) {
                RaceNoticeHud_SetState(hud, 7);
            } else if (finishState == 3) {
                RaceNoticeHud_SetState(hud, 9);
            } else if (finishState == 4) {
                RaceNoticeHud_SetState(hud, 17);
            } else if (finishState == 5) {
                RaceNoticeHud_SetState(hud, 5);
            }
            self->finishMessageShown = 1;
        }
        {
            s32 i;

            for (i = 0; i < 4; i++) {
                switch (self->hideMessages[i]) {
                /* Remove notices: 0 Direct Attack, 1 Destiny Draw, 2 Action Points, 3 Wrong Way, 4 Ranking Penalty, 5 dark screen, 6 red screen, 7 Retire. 8 has no notice. */
                case 0:
                    RaceNoticeHud_SetState(hud, 12);
                    break;
                case 1:
                    RaceNoticeHud_SetState(hud, 14);
                    break;
                case 2:
                    RaceNoticeHud_SetState(hud, 16);
                    break;
                case 3:
                    RaceNoticeHud_SetState(hud, 20);
                    break;
                case 4:
                    RaceNoticeHud_SetState(hud, 22);
                    break;
                case 5:
                    RaceNoticeHud_SetState(hud, 24);
                    break;
                case 6:
                    RaceNoticeHud_SetState(hud, 26);
                    break;
                case 7:
                    RaceNoticeHud_SetState(hud, 18);
                    break;
                case 8:
                    break;
                }
                self->hideMessages[i] = -1;
            }
        }
    } else {
        {
            s32 i;

            for (i = 0; i < 4; i++) {
                /* Still racing: show new notices with the same numbers, then remove the old ones. */
                switch (self->showMessages[i]) {
                case 0:
                    RaceNoticeHud_SetState(hud, 11);
                    break;
                case 1:
                    RaceNoticeHud_SetState(hud, 13);
                    break;
                case 2:
                    RaceNoticeHud_SetState(hud, 15);
                    break;
                case 3:
                    RaceNoticeHud_SetState(hud, 19);
                    RaceNoticeHud_SetState(hud, 14);
                    break;
                case 4:
                    RaceNoticeHud_SetState(hud, 21);
                    break;
                case 5:
                    RaceNoticeHud_SetState(hud, 23);
                    break;
                case 6:
                    RaceNoticeHud_SetState(hud, 25);
                    break;
                case 7:
                    RaceNoticeHud_SetState(hud, 17);
                    break;
                case 8:
                    break;
                }
                self->showMessages[i] = -1;
            }
        }
        {
            s32 i;

            for (i = 0; i < 4; i++) {
                switch (self->hideMessages[i]) {
                case 0:
                    RaceNoticeHud_SetState(hud, 12);
                    break;
                case 1:
                    RaceNoticeHud_SetState(hud, 14);
                    break;
                case 2:
                    RaceNoticeHud_SetState(hud, 16);
                    break;
                case 3:
                    RaceNoticeHud_SetState(hud, 20);
                    break;
                case 4:
                    RaceNoticeHud_SetState(hud, 22);
                    break;
                case 5:
                    RaceNoticeHud_SetState(hud, 24);
                    break;
                case 6:
                    RaceNoticeHud_SetState(hud, 26);
                    break;
                case 7:
                    RaceNoticeHud_SetState(hud, 18);
                    break;
                case 8:
                    break;
                }
                self->hideMessages[i] = -1;
            }
        }
    }
    /* Now the lines for harmful effects. */
    hud = raceHud->statusHuds[self->racerIndex];
    {
        s32 speedDown = 0;
        s32 handlingDown = 0;
        s32 gaugeDown = 0;
        s32 noBrake = 0;
        s32 i;

        for (i = 0; i < 20; i++) {
            /* Look for running effects: 31 speed down, 33 handling down, 11 gauge rate down, 14 brakes do not work. */
            if (self->effects[i].type == 31 && self->effects[i].time > 0) {
                speedDown = 1;
            }
            if (self->effects[i].type == 33 && self->effects[i].time > 0) {
                handlingDown = 1;
            }
            if (self->effects[i].type == 11 && self->effects[i].time > 0) {
                gaugeDown = 1;
            }
            if (self->effects[i].type == 14 && self->effects[i].time > 0) {
                noBrake = 1;
            }
        }
        /* unk410 remembers which lines are shown, so each change is sent only once. */
        if (speedDown) {
            if (!(*(u32 *)self->unk410 & 1)) {
                RaceStatusHud_SetMessage(hud, 0, 1);
                *(u32 *)self->unk410 |= 1;
            }
        } else if (*(u32 *)self->unk410 & 1) {
            RaceStatusHud_SetMessage(hud, 0, 0);
            *(u32 *)self->unk410 &= ~1;
        }
        if (handlingDown) {
            if (!(*(u32 *)self->unk410 & 2)) {
                RaceStatusHud_SetMessage(hud, 1, 1);
                *(u32 *)self->unk410 |= 2;
            }
        } else if (*(u32 *)self->unk410 & 2) {
            RaceStatusHud_SetMessage(hud, 1, 0);
            *(u32 *)self->unk410 &= ~2;
        }
        if (gaugeDown) {
            if (!(*(u32 *)self->unk410 & 8)) {
                RaceStatusHud_SetMessage(hud, 3, 1);
                *(u32 *)self->unk410 |= 8;
            }
        } else if (*(u32 *)self->unk410 & 8) {
            RaceStatusHud_SetMessage(hud, 3, 0);
            *(u32 *)self->unk410 &= ~8;
        }
        if (noBrake) {
            if (!(*(u32 *)self->unk410 & 4)) {
                RaceStatusHud_SetMessage(hud, 2, 1);
                *(u32 *)self->unk410 |= 4;
            }
        } else if (*(u32 *)self->unk410 & 4) {
            RaceStatusHud_SetMessage(hud, 2, 0);
            *(u32 *)self->unk410 &= ~4;
        }
    }
}
