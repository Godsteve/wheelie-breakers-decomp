/* game/story/race_racemonsterhud__800BC740.c: RaceMonsterHud_SetGauge. Belongs to game/story/race_racemonsterhud.c, kept apart because its declarations differ from its neighbours'. */
/* 800BC740 size 0xC8 tested: ratio monster 19C/19E to frame 0-99 | live: called 0..1: bar length follows */
#include "wb/story.h"

typedef struct MonsterHud {
    u8 unk0[0x34];
    void *gaugeModel;       /* 0x034 */
    u8 unk38[0x30];
    void *gaugeAnim;        /* 0x068 */
    u8 unk6C[0xCC];
    f32 gauge;              /* 0x138 */
} MonsterHud;
void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *animObj);

/* Sets the gauge over a monster. gauge goes from 0 to 1 and chooses one of the 100 frames of the gauge
 * animation. isChecked has no effect. */
void RaceMonsterHud_SetGauge(MonsterHud *self, f32 gauge, s32 isChecked) {
    s32 frame = (s32)(100.0f * gauge) - 1;

    /* Keep the frame between 0 and 99. */
    if (frame > 99) {
        frame = 99;
    } else if (frame < 0) {
        frame = 0;
    }
    Anm_SetFrame(self->gaugeAnim, frame);
    Model_SetAnim(self->gaugeModel, Anm_GetObj(self->gaugeAnim));
    if (isChecked) {
        if (self->gauge < gauge) {
            /* both values are compared here but nothing is done with the result */
            f32 gain = gauge - self->gauge;
        }
    }
    self->gauge = gauge;
}
