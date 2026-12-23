/* game/menu/race_race_hud_map_part2.c  0x800E3648-0x800E3674. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CRaceMapHud_Start(void *arg0);
void CRaceMapHud_Update(void);

/* 800E3648 size 0x28 tested: flag cc = 1, d0 = 0, icons -1 | live: runs again at each race restart (RaceHud_Reset); called by hand it cleared the shown flag +d0 and the map disappeared until the race shows it */
void CRaceMapHud_Start(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xCC) = 1;
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
    M2C_FIELD(arg0, s32 *, 0xEC) = -1;
    M2C_FIELD(arg0, s32 *, 0xF0) = -1;
    M2C_FIELD(arg0, s32 *, 0xF4) = -1;
    M2C_FIELD(arg0, s32 *, 0xF8) = -1;
}

/* 800E3670 size 0x4 likely: empty, called from the HUD update list | live: ran only where expected */
void CRaceMapHud_Update(void) {

}
