/* game/menu/tune_dwhell_tune_edit_part8.c  0x800CF014-0x800CF0C4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 Anm_GetObj(s32);
M2C_UNK Anm_Restart(s32);
void CDwhellTuneView_PlayArrow(void *arg0, s32 arg1);
M2C_UNK Model_SetAnim(s32, s32);
void __sinit_dwhell_tune_view(void);
extern Vec3f lbl_802A6C78;

/* 800CF014 size 0x8C tested: plays left/right arrow anim | live: called 0: lower arrow flashes red, 1: upper arrow */
void CDwhellTuneView_PlayArrow(void *arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        Anm_Restart(M2C_FIELD(M2C_FIELD(arg0, void **, 0xD0), s32 *, 0));
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 0xC4), Anm_GetObj(M2C_FIELD(M2C_FIELD(arg0, void **, 0xD0), s32 *, 0)));
        return;
    case 1:
        Anm_Restart(M2C_FIELD(M2C_FIELD(arg0, void **, 0xD0), s32 *, 4));
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 0xC4), Anm_GetObj(M2C_FIELD(M2C_FIELD(arg0, void **, 0xD0), s32 *, 4)));
        return;
    }
}

/* 800CF0A0 size 0x24 guess: static init of a vector, no callers | live: ran only where expected */
/* Start-up code of this source file: fills a constant position offset (-80, 0, -16) used by the Duel Runner
 * tuning view. */
void __sinit_dwhell_tune_view(void) {
    lbl_802A6C78.x = -80.0f;
    lbl_802A6C78.y = 0.0f;
    lbl_802A6C78.z = -16.0f;
}
