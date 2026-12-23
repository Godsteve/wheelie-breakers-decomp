/* game/race2/race_race_game_task_part3.c  0x80092534-0x800926AC. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 CRaceGameTask_OnChildEnd(void);
s32 CRaceGameTask_OnDraw(void *self);
s32 CRaceGameTask_OnDraw2(void *self);
s32 CRaceGameTask_VCall48(void *arg0);
s32 CRaceGameTask_VCall4C(void *arg0);
s32 CRaceGameTask_VCall50(void *arg0);
s32 CRaceGameTask_VCall54(void);
s32 CRaceGameTask_VCall5C(void *arg0);
void RaceManager_Draw(void *race);
void RaceManager_DrawEffects(void *race);
void RaceManager_UpdateDisplay(void *arg0);
void RaceManager_UpdateErrorPause(void *arg0);
void RaceManager_UpdateFade(void *arg0);
s32 RaceManager_UpdatePaused(void *arg0);

/* 80092534 size 0x3C proven: vtable+48, forwards to race 8003ECD4 */
s32 CRaceGameTask_VCall48(void *arg0) {
    void *temp_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C) == 1) {
        temp_r3 = M2C_FIELD(arg0, void **, 0x14);
        if (temp_r3 != NULL) {
            RaceManager_UpdatePaused(temp_r3);
        }
    }
    return 0;
}

/* 80092570 size 0x3C proven: vtable+4C, forwards to race 8003F2DC */
s32 CRaceGameTask_VCall4C(void *arg0) {
    void *temp_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C) == 1) {
        temp_r3 = M2C_FIELD(arg0, void **, 0x14);
        if (temp_r3 != NULL) {
            RaceManager_UpdateErrorPause(temp_r3);
        }
    }
    return 0;
}

/* 800925AC size 0x3C proven: vtable+50, forwards to race 8003F364 */
s32 CRaceGameTask_VCall50(void *arg0) {
    void *temp_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C) == 1) {
        temp_r3 = M2C_FIELD(arg0, void **, 0x14);
        if (temp_r3 != NULL) {
            RaceManager_UpdateDisplay(temp_r3);
        }
    }
    return 0;
}

/* 800925E8 size 0x8 proven: vtable+54, empty */
s32 CRaceGameTask_VCall54(void) {
    return 0;
}

/* 800925F0 size 0x3C proven: vtable+5C, forwards to race 8003F4E0 */
s32 CRaceGameTask_VCall5C(void *arg0) {
    void *temp_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C) == 1) {
        temp_r3 = M2C_FIELD(arg0, void **, 0x14);
        if (temp_r3 != NULL) {
            RaceManager_UpdateFade(temp_r3);
        }
    }
    return 0;
}

/* 8009262C size 0x3C proven: vtable+68, forwards to race 8003F540 */
/* Draws the race once it is running (state 1). */
s32 CRaceGameTask_OnDraw(void *self) {
    switch (M2C_FIELD(self, s32 *, 0x1C)) {
    case 0:
        break;
    case 1:
        RaceManager_Draw(M2C_FIELD(self, void **, 0x14));
        break;
    }
    return 0;
}

/* 80092668 size 0x3C likely: vtable+6C, forwards to race 8003F758 | live: ran only where expected */
/* Draws the effects of the race in a second pass, once the race is running (state 1). */
s32 CRaceGameTask_OnDraw2(void *self) {
    switch (M2C_FIELD(self, s32 *, 0x1C)) {
    case 0:
        break;
    case 1:
        RaceManager_DrawEffects(M2C_FIELD(self, void **, 0x14));
        break;
    }
    return 0;
}

/* 800926A4 size 0x8 proven: vtable+70, empty */
s32 CRaceGameTask_OnChildEnd(void) {
    return 0;
}
