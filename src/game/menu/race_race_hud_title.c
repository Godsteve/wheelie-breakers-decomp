/* game/menu/race_race_hud_title.c  0x800E49AC-0x800E4A50. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
s32 RaceTitleHud_ctor(void *arg0);
void *RaceTitleHud_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800E49AC size 0x1C tested: clears model, panes and three texts | live: one call from RaceHud_Init per race load; the object is the one that Create, Update, Draw and the dtor get later */
s32 RaceTitleHud_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    return (s32) arg0;
}

/* 800E49C8 size 0x88 tested: frees model and panes | live: one call from RaceHud_dtor when the race is left with Exit, on the object that Update and Draw got each frame, with delete flag 1; never at any other time */
void *RaceTitleHud_dtor(void *arg0, s32 arg1) {
    CTextPaneSet *temp_r3_2;
    void *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 0);
        if (temp_r3 != NULL) {
            Model_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 0) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, CTextPaneSet **, 0x34);
        if (temp_r3_2 != NULL) {
            CTextPaneSet_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, CTextPaneSet **, 0x34) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
