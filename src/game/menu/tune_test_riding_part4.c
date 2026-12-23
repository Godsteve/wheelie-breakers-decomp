/* game/menu/tune_test_riding_part4.c  0x800DF36C-0x800DF3F0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 Anm_GetObj(s32);
s32 Anm_IsEnd(void *arg0);
M2C_UNK Anm_Restart(s32, void *);
s32 CTestRidingView_IsDecideEnd(void *arg0);
void CTestRidingView_PlayDecide(void *arg0);
M2C_UNK Model_SetAnim(s32, s32);
void __sinit_test_riding(void);
extern Vec3f lbl_802A6CC0;

/* 800DF36C size 0x54 tested: decide anim | live: called once on "a"; with it off the button does not flash and the ride never starts because the anim never ends */
void CTestRidingView_PlayDecide(void *arg0) {
    s32 temp_r31;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 0x10);
    temp_r31 = M2C_FIELD(temp_r4, s32 *, 8);
    Anm_Restart(temp_r31, temp_r4);
    Model_SetAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(temp_r31));
}

/* 800DF3C0 size 0xC tested: Anm_Step of decide anim | live: forced to 1: the screen ended at once and loading began; forced to 0: it stayed */
s32 CTestRidingView_IsDecideEnd(void *arg0) {
    return Anm_IsEnd(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 8));
}

/* 800DF3CC size 0x24 tested: static init, no callers | live: writes (-80,0,-28) to 802A6CC0; changing it to (0,0,28) moved the NEW mark from above left to below the course button */
/* Start-up code of this source file: fills a constant position offset (-80, 0, -28), used to place the NEW mark
 * of the test ride screen. */
void __sinit_test_riding(void) {
    lbl_802A6CC0.x = -80.0f;
    lbl_802A6CC0.y = 0.0f;
    lbl_802A6CC0.z = -28.0f;
}
