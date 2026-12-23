/* game/race2/race_hud_race_gauge_hud__80087D74.c: RaceGaugeHud_SetSpeedRatio. Belongs to game/race2/race_hud_race_gauge_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80087D74 size 0x134 proven: meter anim frame from ratio and level max */
#include "wb/race2.h"

void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
typedef struct SpeedMeterTable {
    s32 maxFrame[20];
} SpeedMeterTable;
extern const SpeedMeterTable sSpeedMeterMaxFrame;
void Anm_SetFrame(Anm *anm, f32 frame);

/* Moves the speed meter to a ratio from 0 to 1. The length of the meter depends on speedLevel. */
void RaceGaugeHud_SetSpeedRatio(RaceGaugeHud *self, f32 ratio) {
    if (self->anm104[0] != NULL) {
        SpeedMeterTable table = sSpeedMeterMaxFrame;
        s32 maxFrame = table.maxFrame[self->speedLevel];
        s32 frame = ratio * maxFrame;

        /* Keep the frame inside the animation. */
        if (frame > maxFrame) {
            frame = maxFrame;
        } else if (frame < 0) {
            frame = 0;
        }
        /* Two animations together make up the meter. */
        Anm_SetFrame(self->anm104[0], frame);
        Model_SetAnim(self->model84, Anm_GetObj(self->anm104[0]));
        Anm_SetFrame(self->anm104[1], frame);
        Model_SetAnim(self->model84, Anm_GetObj(self->anm104[1]));
    }
}
