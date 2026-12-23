/* game/story/race_racenoticehud_part2.c  0x800C4940-0x800C4990. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void RaceNoticeHud_Empty(void);
void RaceNoticeHud_Reset(void *arg0);
void RaceNoticeHud_SetTime(void *arg0, f32 farg0);

/* 800C4940 size 0x4 proven: empty function */
void RaceNoticeHud_Empty(void) {

}

/* 800C4944 size 0x4C tested: initial state | live: call clears every notice */
void RaceNoticeHud_Reset(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x118) = 1;
    M2C_FIELD(arg0, s32 *, 0x11C) = 0;
    M2C_FIELD(arg0, s32 *, 0x120) = 0;
    M2C_FIELD(arg0, s32 *, 0x124) = 0;
    M2C_FIELD(arg0, s32 *, 0x128) = 0;
    M2C_FIELD(arg0, s32 *, 0x12C) = 0;
    M2C_FIELD(arg0, s32 *, 0x130) = 0;
    M2C_FIELD(arg0, s32 *, 0x134) = 0;
    M2C_FIELD(arg0, s32 *, 0x138) = 0;
    M2C_FIELD(arg0, s32 *, 0x13C) = 0;
    M2C_FIELD(arg0, s32 *, 0x140) = 0;
    M2C_FIELD(arg0, s32 *, 0x144) = 0;
    M2C_FIELD(arg0, s32 *, 0x148) = 0;
    M2C_FIELD(arg0, s32 *, 0x14C) = 0;
    M2C_FIELD(arg0, s32 *, 0x150) = 0;
    RaceNoticeHud_SetTime(arg0, 0.0f);
}
