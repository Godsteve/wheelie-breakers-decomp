/* game/story/menu_tuneupview_part4.c  0x800B7E58-0x800B7F4C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 Anm_IsEnd(void *arg0);
s32 TuneUpView_IsButtonAnimEnd(TuneUpView *self, s32 arg1);
void TuneUpView_sinit(void);
extern StoryVec3 lbl_802A6A30;

/* 800B7E58 size 0xD4 tested: tests end of the current button anim; class name invented | live: off/on on the tune-up screen */
s32 TuneUpView_IsButtonAnimEnd(TuneUpView *self, s32 arg1) {
    s32 temp_r0;
    s32 temp_r31;
    s32 var_r6;

    var_r6 = 0;
    temp_r0 = M2C_FIELD(&self->models[arg1], s32 *, 0x128);
    switch (temp_r0) {                              /* irregular */
    case 0:
        var_r6 = Anm_IsEnd(M2C_FIELD(&self->models[arg1 * 6], void **, 0x38));
        break;
    case 1:
        var_r6 = Anm_IsEnd(M2C_FIELD(&self->models[(arg1 * 6) + 2], void **, 0x38));
        break;
    case 2:
        temp_r31 = arg1 * 6;
        Anm_IsEnd(M2C_FIELD(&self->models[temp_r31 + 4], void **, 0x38));
        var_r6 = Anm_IsEnd(M2C_FIELD(&self->models[temp_r31 + 5], void **, 0x38));
        break;
    }
    return var_r6;
}

/* 800B7F2C size 0x20 proven: static init of vec3 802A6A30 (-140,0,0) */
/* Runs at program start and sets the offset between a button and its NEW mark. The vector is used by the
 * tune-up menu, not by the story menu. */
void TuneUpView_sinit(void) {
    lbl_802A6A30.x = -140.0f;
    lbl_802A6A30.y = 0.0f;
    lbl_802A6A30.z = 0.0f;
}
