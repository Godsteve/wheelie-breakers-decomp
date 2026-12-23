/* game/menu/tune_dwhell_tune_edit__800CEA60.c: CDwhellTuneView_SetStatusGauge. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CEA60 size 0x14C tested: three gauge anims, frame = value/20*100, up/down effect anims | live: called 18/10/2: the three bars get those lengths */
#include "wb/menu.h"

f32 Anm_GetFrame(void *arg0);
typedef struct TuneViewPart {
    /* 0x00 */ void *model;
    /* 0x04 */ s32 unk4[2];
    /* 0x0C */ void **anims; /* value, up, down */
    /* 0x10 */ s32 animCount;
} TuneViewPart; /* size 0x14 */

typedef struct TuneView {
    /* 0x00 */ u8 unk0[0x74];
    /* 0x74 */ TuneViewPart parts[8];
} TuneView;

void *Anm_GetObj(void *anim);
void Anm_SetFrame(void *anim, f32 frame);
void Model_SetAnim(void *model, void *animObj);

/* Sets one of the three gauges of the Duel Runner: 0 top speed, 1 acceleration, 2 maneuverability. A value of
 * 20 fills the gauge. A second animation shows whether the value went up or down. */
void CDwhellTuneView_SetStatusGauge(TuneView *self, u32 gauge, s32 value) {
    f32 oldFrame;
    f32 frame;
    TuneViewPart *part;

    if (gauge >= 3) {
        gauge = 2;
    }
    /* 20 and more lie past the end of the animation. */
    if (value >= 20) {
        value = 99;
    }
    {
        u8 partIndex[3] = {0, 1, 2};

        part = &self->parts[partIndex[gauge]];
        /* The gauge has 100 frames. */
        frame = value / 20.0f;
        frame *= 100.0f;
        oldFrame = Anm_GetFrame(part->anims[0]);
        Anm_SetFrame(part->anims[0], frame);
        Model_SetAnim(part->model, Anm_GetObj(part->anims[0]));
        /* Not when the gauge was empty, which is the case for the first value. */
        if (oldFrame != 0.0f) {
            /* Up: animation 1. Down: animation 2. */
            if (oldFrame < frame) {
                Anm_Restart(part->anims[1]);
                Model_SetAnim(part->model, Anm_GetObj(part->anims[1]));
            } else if (oldFrame > frame) {
                Anm_Restart(part->anims[2]);
                Model_SetAnim(part->model, Anm_GetObj(part->anims[2]));
            }
        }
    }
}
