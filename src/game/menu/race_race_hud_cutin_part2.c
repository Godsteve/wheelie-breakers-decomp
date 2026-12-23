/* game/menu/race_race_hud_cutin_part2.c  0x80121754-0x8012177C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void RaceCutinHud_Reset(void);
void RaceCutinHud_Start(void *arg0);

/* 80121754 size 0x4 guess: empty | live: ran only where expected */
void RaceCutinHud_Reset(void) {

}

/* 80121758 size 0x24 proven: active flag +68 */
void RaceCutinHud_Start(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x68) = 1;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    M2C_FIELD(arg0, s32 *, 0x70) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
}
