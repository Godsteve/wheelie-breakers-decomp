/* game/engine/system_lw_task_part2.c  0x80015650-0x80015698. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 CLwTask_OnInit(void);
s32 CLwTask_OnLoadWait(void);
s32 CLwTask_OnSleep(void);
s32 CLwTask_OnStart(void);
s32 CLwTask_OnUpdate(void);
s32 CLwTask_OnUpdateMode1(void);
s32 CLwTask_OnUpdateMode2(void);
s32 CLwTask_OnWaitChild(void);
s32 CLwTask_OnWake(void);

/* 80015650 size 0x8 likely: default slot 30, called in state 1 | live: not reached */
s32 CLwTask_OnInit(void) {
    return 0;
}

/* 80015658 size 0x8 likely: default slot 34, called every frame in state 2 | live: not reached */
s32 CLwTask_OnLoadWait(void) {
    return 0;
}

/* 80015660 size 0x8 likely: default slot 38, state 3, which then becomes 6 | live: ran only where expected */
s32 CLwTask_OnStart(void) {
    return 0;
}

/* 80015668 size 0x8 tested: default slot 3C, called in state 4 | live: called Sleep on the race task: state C then 4, OnSleep each frame, race stands still, picture empty */
s32 CLwTask_OnSleep(void) {
    return 0;
}

/* 80015670 size 0x8 tested: default slot 40, state 5, which then becomes 6 | live: called Wake: state 5 once (OnWake 1 call) then 6, race goes on; does nothing in other states */
s32 CLwTask_OnWake(void) {
    return 0;
}

/* 80015678 size 0x8 proven: default slot 44, state 6 with mode 0 */
s32 CLwTask_OnUpdate(void) {
    return 0;
}

/* 80015680 size 0x8 likely: default slot 48, state 6 with pause mode 1 | live: not reached */
s32 CLwTask_OnUpdateMode1(void) {
    return 0;
}

/* 80015688 size 0x8 tested: default slot 4C, state 6 with pause mode 2 | live: counted: ran exactly while the Wii Remote error screen was shown. Mode 2 = error pause */
s32 CLwTask_OnUpdateMode2(void) {
    return 0;
}

/* 80015690 size 0x8 tested: default slot 70, called in states 7 and 8 | live: parent menu tasks stay in state 7 while the child race task runs; request on the race task gave state 7 */
s32 CLwTask_OnWaitChild(void) {
    return 0;
}
