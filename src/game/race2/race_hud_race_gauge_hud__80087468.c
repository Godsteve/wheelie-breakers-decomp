/* game/race2/race_hud_race_gauge_hud__80087468.c: RaceGaugeHud_Start. Belongs to game/race2/race_hud_race_gauge_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80087468 size 0x248 likely: container Start | live: ran only where expected */
#include "wb/race2.h"

void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
typedef struct SpeedMeterTable {
    s32 maxFrame[20];
} SpeedMeterTable;
extern const SpeedMeterTable sSpeedMeterMaxFrame;

#pragma dont_inline off
#pragma inline_depth(8)
/* same body as RaceGaugeHud_SetSpeedRatio, built in by the compiler */
static inline void GaugeHud_ApplySpeedRatio(RaceGaugeHud *self, f32 ratio) {
    if (self->anm104[0] != NULL) {
        SpeedMeterTable table = sSpeedMeterMaxFrame;
        s32 maxFrame = table.maxFrame[self->speedLevel];
        s32 frame = ratio * maxFrame;

        if (frame > maxFrame) {
            frame = maxFrame;
        } else if (frame < 0) {
            frame = 0;
        }
        Anm_SetFrame(self->anm104[0], frame);
        Model_SetAnim(self->model84, Anm_GetObj(self->anm104[0]));
        Anm_SetFrame(self->anm104[1], frame);
        Model_SetAnim(self->model84, Anm_GetObj(self->anm104[1]));
    }
}

/* Puts the gauge display into its start state: visible, all 12 counter lamps off, charge and speed at 0. */
void RaceGaugeHud_Start(RaceGaugeHud *self) {
    s32 i;
    s32 first = 0;

    self->unk110 = 1;
    self->state114 = 0;
    self->state118 = 0;
    for (i = 0; i < 12; i++) {
        self->counterOn[i] = 0;
    }
    self->unk14C = 0;
    self->flagLampOn = 0;
    self->unk154 = 0;
    self->counterCount = 0;
    /* Show the first frame (value 0) on the gauge models. */
    Anm_SetFrame(self->anm90, first);
    Model_SetAnim(self->model40, Anm_GetObj(self->anm90));
    Anm_SetFrame(self->chargeAnm, first);
    Model_SetAnim(self->chargeModel, Anm_GetObj(self->chargeAnm));
    /* Only when the animations of the base were loaded. */
    if (self->anm88[0] != NULL) {
        Anm_SetFrame(self->anm88[0], first);
        Model_SetAnim(self->model3C, Anm_GetObj(self->anm88[0]));
        Anm_SetFrame(self->anm88[1], first);
        Model_SetAnim(self->model3C, Anm_GetObj(self->anm88[1]));
    }
    self->speedLevel = 0;
    /* Speed meter back to 0. */
    GaugeHud_ApplySpeedRatio(self, 0.0f);
}
