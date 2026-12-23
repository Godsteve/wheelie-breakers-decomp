/* game/menu/matchup_match_up_entry.c  0x8010FFF0-0x80110084. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpEntry_Init(void *arg0, s32 arg1);
void CMatchUpEntry_Release(void *arg0);
s32 CMatchUpEntry_ctor(s32 arg0);
s32 CMatchUpEntry_dtor(s32 arg0, s32 arg1);
s32 GameData_GetPlayerCount(void *arg0);
void __dl__FPv(s32 arg0);
extern void *gGameData;

/* 8010FFF0 size 0x40 proven: 0x358 object, player count from game data */
s32 CMatchUpEntry_ctor(s32 arg0) {
    CMatchUpEntry_Init((void *) arg0, GameData_GetPlayerCount(gGameData));
    return arg0;
}

/* 80110030 size 0x54 proven: Release then delete */
s32 CMatchUpEntry_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CMatchUpEntry_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
