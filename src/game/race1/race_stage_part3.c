/* game/race1/race_stage_part3.c  0x8004F85C-0x8004F884. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 Stage_IsGoalLineVisibleCallback(void);
extern void *gStage;

/* 8004F85C size 0x28 tested: draw callback, tests stage flag 0x100 | live: flag 0x100 cleared: pink goal band gone; callback off(0): band back */
s32 Stage_IsGoalLineVisibleCallback(void) {
    if (((void *) gStage != NULL) && !(M2C_FIELD(gStage, s32 *, 0x28FC) & 0x100)) {
        return -1;
    }
    return 0;
}
