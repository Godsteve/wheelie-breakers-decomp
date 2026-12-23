/* game/engine/race_racer_duel__8003A5D0.c: RacerDuel_UpdateMeters. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003A5D0 size 0x118 proven: life, counter and speed level to the HUD */
#include "wb/engine.h"

typedef struct RaceHud { u8 unk0[0x24]; void *gaugeHuds[8]; } RaceHud;
void RaceGaugeHud_SetDCounter(void *hud, s32 count);
void RaceGaugeHud_SetDCounterCharge(void *hud, f32 ratio);
s32 Racer_GetSpeedLevel(Racer *racer);
void RaceGaugeHud_SetSpeedLevel(void *hud, s32 level);
f32 Vec3_Length(Vec3f *v);
f32 Racer_GetMaxSpeed(Racer *racer);
void RaceGaugeHud_SetSpeedRatio(void *hud, f32 ratio);
u32 Racer_GetFlags(Racer *racer);
void RaceGaugeHud_SetBoostGlow(void *hud, s32 on);

/* Sends the values of the lower meters to the display: counters, D-Gauge, speed level, speed and boost light. */
void RacerDuel_UpdateMeters(RacerDuel *self, RaceHud *raceHud) {
    void *hud = raceHud->gaugeHuds[self->racer->index];
    Vec3f velocity;
    f32 speed;
    s32 lamp;

    if (self->dCounter >= 0 && self->dCounter <= 12) {
        RaceGaugeHud_SetDCounter(hud, self->dCounter);
        /* 1000 = full gauge. */
        RaceGaugeHud_SetDCounterCharge(hud, self->dGauge / 1000.0f);
    }
    RaceGaugeHud_SetSpeedLevel(hud, Racer_GetSpeedLevel(self->racer));
    velocity = self->racer->velocity;
    speed = Vec3_Length(&velocity);
    RaceGaugeHud_SetSpeedRatio(hud, speed / Racer_GetMaxSpeed(self->racer));
    lamp = 0;
    /* Racer flag 0x10000 = boost is on. */
    if (Racer_GetFlags(self->racer) & 0x10000) {
        lamp = 1;
    }
    RaceGaugeHud_SetBoostGlow(hud, lamp);
}
