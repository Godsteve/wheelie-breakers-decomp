/* game/menu/race_race_hud_replay.c  0x801185C8-0x80118644. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 arg1);
s32 RaceReplayHud_ctor(void *arg0);
void *RaceReplayHud_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 801185C8 size 0x10 proven: clears */
s32 RaceReplayHud_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    return (s32) arg0;
}

/* 801185D8 size 0x6C proven: frees panes */
void *RaceReplayHud_dtor(void *arg0, s32 arg1) {
    CTextPaneSet *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, CTextPaneSet **, 0xC);
        if (temp_r3 != NULL) {
            CTextPaneSet_dtor(temp_r3, 1);
            M2C_FIELD(arg0, CTextPaneSet **, 0xC) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
