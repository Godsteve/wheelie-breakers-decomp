/* game/engine/system_lw_task_part3.c  0x80015894-0x800158AC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 CLwTask_OnDraw(void);
s32 CLwTask_OnDrawMode1(void);
s32 CLwTask_OnDrawMode2(void);

/* 80015894 size 0x8 likely: default slot 50 | live: ran only where expected */
s32 CLwTask_OnDraw(void) {
    return 0;
}

/* 8001589C size 0x8 tested: default slot 54 | live: counted: run only while the race is paused (R3) or the pause menu shows, 0 calls otherwise. Mode 1 = pause */
s32 CLwTask_OnDrawMode1(void) {
    return 0;
}

/* 800158A4 size 0x8 tested: default slot 58 | live: counted: ran exactly while the Wii Remote error screen was shown. Mode 2 = error pause */
s32 CLwTask_OnDrawMode2(void) {
    return 0;
}
