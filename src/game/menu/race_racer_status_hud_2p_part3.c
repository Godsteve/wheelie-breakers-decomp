/* game/menu/race_racer_status_hud_2p_part3.c  0x801045C8-0x801045D8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void RacerStatusHud2P_SetFieldMonster(s32 arg0, s32 arg1, s32 arg2);

/* 801045C8 size 0x10 tested: live test: Repeated live through its wrapper: 0 shows the orange monster emblem, -1 hides it. RaceManager_UpdateRace passes Racer_GetFieldMonster. Rename the wrapper 8008C6A0 (RacerStatusHud_SetUnk123 */
void RacerStatusHud2P_SetFieldMonster(s32 arg0, s32 arg1, s32 arg2) {
    M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x1230) = arg2;
}
