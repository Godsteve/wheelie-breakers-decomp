/* game/engine/system_lw_task_part7.c  0x8001622C-0x800162CC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CLwTask_FinishLoading(s32 *arg0);
s32 CLwTask_GetState(s32 *arg0);
s32 CLwTask_IsDead(CLwTask *self);
void CLwTask_Kill(s32 *arg0);
void CLwTask_RequestRun(s32 *arg0);
void CLwTask_RequestState7(s32 *arg0);
void CLwTask_RequestState8(s32 *arg0);
void CLwTask_Sleep(s32 *arg0);
void CLwTask_Wake(s32 *arg0);
s32 fn_8001622C(void);

/* 8001622C size 0x8 none:  | live: ran only where expected */
s32 fn_8001622C(void) {
    return 0;
}

/* 80016234 size 0x24 tested: slot 2C, compares state with the dead states | live: with a test block: 1 for states 9 and 10 only (deleted), 0 for the others */
/* Returns 1 when the task has been killed (state 9 or 10) and is about to be deleted. */
s32 CLwTask_IsDead(CLwTask *self) {
    return (u32)(self->state - 9) <= 1;
}

/* 80016258 size 0xC proven: slot 28, sets state 9 which leads to deletion */
void CLwTask_Kill(s32 *arg0) {
    *arg0 = 9;
}

/* 80016264 size 0x18 tested: slot 24, if state 4 sets 0xD, which becomes 5 | live: called Wake: state 5 once (OnWake 1 call) then 6, race goes on; does nothing in other states */
void CLwTask_Wake(s32 *arg0) {
    if ((s32) *arg0 == 4) {
        *arg0 = 0xD;
    }
}

/* 8001627C size 0xC tested: slot 20, sets 0xC, which becomes 4 | live: called Sleep on the race task: state C then 4, OnSleep each frame, race stands still, picture empty */
void CLwTask_Sleep(s32 *arg0) {
    *arg0 = 0xC;
}

/* 80016288 size 0x18 tested: slot 1C, if state 2 sets 0xB, which becomes 3 | live: with a test block: only state 2 (load wait) becomes B (start) */
void CLwTask_FinishLoading(s32 *arg0) {
    if ((s32) *arg0 == 2) {
        *arg0 = 0xB;
    }
}

/* 800162A0 size 0xC tested: slot 18, sets 0x10, which becomes 8 | live: state 10h then 8 after the call */
void CLwTask_RequestState8(s32 *arg0) {
    *arg0 = 0x10;
}

/* 800162AC size 0xC tested: slot 14, sets 0xF, which becomes 7 | live: parent menu tasks stay in state 7 while the child race task runs; request on the race task gave state 7 */
void CLwTask_RequestState7(s32 *arg0) {
    *arg0 = 0xF;
}

/* 800162B8 size 0xC tested: slot 10, sets 0xE, which becomes 6 | live: state 7 or 8 back to 6 after the call and the race goes on */
void CLwTask_RequestRun(s32 *arg0) {
    *arg0 = 0xE;
}

/* 800162C4 size 0x8 proven: slot 0C, returns field 0 */
s32 CLwTask_GetState(s32 *arg0) {
    return *arg0;
}
