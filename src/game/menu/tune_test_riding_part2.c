/* game/menu/tune_test_riding_part2.c  0x800DE7A4-0x800DE87C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CTestRidingView_Create(void *arg0);
void CTestRidingView_Draw(void *arg0);
void CTestRidingView_Release(void *arg0);
s32 CTestRidingView_ctor(s32 arg0);
s32 CTestRidingView_dtor(s32 arg0, s32 arg1);
void CTestRiding_Draw(void *arg0);
void MenuData_Draw(void *arg0);
void __dl__FPv(s32 arg0);

/* 800DE7A4 size 0x38 proven: view draw plus frame */
void CTestRiding_Draw(void *arg0) {
    CTestRidingView_Draw(M2C_FIELD(arg0, void **, 8));
    MenuData_Draw(M2C_FIELD(arg0, void **, 4));
}

/* 800DE7DC size 0x1C tested: table lbl_8026F920[cursor], passed to race setup | live: called once when leaving with "City - Midtown"; the ride that followed was City - Midtown */
extern s32 sTestRidingCourseIds[];

typedef struct TestRidingCourse {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ s8 course;
} TestRidingCourse;

/* Returns the course id for the place at the cursor of the test ride screen. */
s32 CTestRiding_GetCourseId(TestRidingCourse *self) {
    return sTestRidingCourseIds[self->course];
}

/* 800DE7F8 size 0x30 proven: calls Create */
s32 CTestRidingView_ctor(s32 arg0) {
    CTestRidingView_Create((void *) arg0);
    return arg0;
}

/* 800DE828 size 0x54 proven: Release then delete */
s32 CTestRidingView_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CTestRidingView_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
