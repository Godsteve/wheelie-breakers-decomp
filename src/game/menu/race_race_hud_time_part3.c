/* game/menu/race_race_hud_time_part3.c  0x800FC8E0-0x800FC958. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void RaceTimeHud_SetState(void *arg0, s32 arg1);

/* 800FC8E0 size 0x78 proven: 0 hide, 1 show, 2 fade variants */
void RaceTimeHud_SetState(void *arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        M2C_FIELD(arg0, s32 *, 0x18) = 0;
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x18) = 1;
        return;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x1C) = 1;
        M2C_FIELD(arg0, f32 *, 0x34) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x38) = -0x100;
        return;
    case 3:
        M2C_FIELD(arg0, s32 *, 0x1C) = 3;
        M2C_FIELD(arg0, f32 *, 0x34) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x38) = -1;
        return;
    }
}
