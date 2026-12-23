/* game/menu/matchup_match_up_top_task.c  0x8011B820-0x8011B8CC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CMatchUpTopMenu_ctor(void *arg0);
void *CMatchUpTopMenu_dtor(void *arg0, s32 arg1);
void *CMatchUpTopView_dtor(void *arg0, s32 arg1);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8011B820 size 0x24 tested: clears members | live: creates the Matchup Mode menu object when the mode opens and when a race returns to it; Start, Exec, Draw then get this object */
s32 CMatchUpTopMenu_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    M2C_FIELD(arg0, s8 *, 0x19) = 0;
    return (s32) arg0;
}

/* 8011B844 size 0x88 tested: frees members then delete | live: one call when the choice opens Player Entry, same object, delete flag 1 */
void *CMatchUpTopMenu_dtor(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            CMatchUpTopView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, void **, 8);
        if (temp_r3_2 != NULL) {
            MenuDialogOk_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, void **, 8) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
