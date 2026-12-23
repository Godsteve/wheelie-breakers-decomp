/* game/menu/race_race_hud_map_part3.c  0x800E3994-0x800E39C0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CRaceMapHud_SetVisible(void *arg0, s32 arg1);

/* 800E3994 size 0x2C proven: flag d0 = 0 or 1 */
void CRaceMapHud_SetVisible(void *arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        M2C_FIELD(arg0, s32 *, 0xD0) = 0;
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0xD0) = 1;
        return;
    }
}
