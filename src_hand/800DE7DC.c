extern s32 sTestRidingCourseIds[];

typedef struct TestRidingCourse {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ s8 course;
} TestRidingCourse;

/* Returns the course id for the place at the cursor of the test ride screen. */
s32 CTestRiding_GetCourseId(TestRidingCourse *self) {
    return sTestRidingCourseIds[self->course];
}
