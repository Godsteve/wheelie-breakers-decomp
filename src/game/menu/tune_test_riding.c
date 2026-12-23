/* game/menu/tune_test_riding.c  0x800DE060-0x800DE140. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CTestRidingView_dtor(s32 arg0, s32 arg1);
void *CTestRiding_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800DE060 size 0x6C tested: 0x68 object, start course from gGame->3550 | live: once from Task_Init on the new object used by WaitLoad and Exec afterwards */
typedef struct TestRiding {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 done;
    /* 0x02 */ u8 next;
    /* 0x03 */ u8 busy;
    /* 0x04 */ void *view;
    /* 0x08 */ void *dialog;
    /* 0x0C */ u8 unlockedCourses;
    /* 0x0D */ u8 cursor;
    /* 0x10 */ s32 courseIds[13];
    /* 0x44 */ u8 unk44[0x1C];
    /* 0x60 */ CButtonGuide *buttonGuide;
} TestRiding;

typedef struct GameDataTestRide {
    /* 0x0000 */ u8 unk0[0x3550];
    /* 0x3550 */ s32 unlockedCourses;
} GameDataTestRide;

extern GameDataTestRide *gGameData;
void *memset(void *dst, s32 value, u32 size);

/* Constructor of the course choice for a test ride. It copies the mask of open courses from the game data. */
TestRiding *CTestRiding_ctor(TestRiding *self) {
    self->view = NULL;
    self->dialog = NULL;
    self->state = 0;
    self->buttonGuide = NULL;
    self->cursor = 0;
    self->done = 0;
    self->next = 0;
    self->busy = 0;
    self->unlockedCourses = gGameData->unlockedCourses;
    memset(self->courseIds, 0, sizeof(self->courseIds));
    return self;
}

/* 800DE0CC size 0x74 tested: frees view | live: once with (object,1) from Task_Exec at the moment the screen ends */
void *CTestRiding_dtor(void *arg0, s32 arg1) {
    s32 temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, s32 *, 8);
        if (temp_r3 != 0) {
            CTestRidingView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, s32 *, 8) = 0;
        }
        M2C_FIELD(arg0, s32 *, 4) = 0;
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
