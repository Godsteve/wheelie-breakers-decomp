/* game/menu/tune_test_riding__800DE474.c: CTestRiding_Exec. Belongs to game/menu/tune_test_riding.c, kept apart because its declarations differ from its neighbours'. */
/* 800DE474 size 0x330 tested: left/right course 0..0xc, A decide, B cancel | live: off: right key does nothing; on: course changes, a starts the ride */
#include "wb/menu.h"

s32 CTestRidingView_IsDecideEnd(void *arg0);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

#define COURSE_COUNT 13

typedef struct SaveSlot {
    /* 0x000 */ u8 unk0[0x9B4];
    /* 0x9B4 */ u32 newCourses; /* one bit per course id */
} SaveSlot;

typedef struct GameDataRiding {
    /* 0x0000 */ u8 unk0[0x3550];
    /* 0x3550 */ s32 testRidingCourse;
    /* 0x3554 */ u8 unk3554[0x45E1];
    /* 0x7B35 */ u8 modified;
    /* 0x7B36 */ u8 player;
    /* 0x7B37 */ u8 unk7B37;
    /* 0x7B38 */ s32 pad;
} GameDataRiding;

typedef struct TestRiding {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 waitType;
    /* 0x02 */ u8 nextState;
    /* 0x03 */ u8 waiting;
    /* 0x04 */ void *menuData;
    /* 0x08 */ void *view;
    /* 0x0C */ s8 course;
    /* 0x0D */ u8 startRide;
    /* 0x0E */ u8 unkE[2];
    /* 0x10 */ s32 courseNames[COURSE_COUNT];
    /* 0x44 */ u8 courseIsNew[COURSE_COUNT];
    /* 0x51 */ u8 courseOpen[COURSE_COUNT];
} TestRiding;

extern GameDataRiding *gGameData;
extern void *g_padManager;
extern s32 sTestRidingCourseIds[];
SaveSlot *GameData_GetActiveSlot(void *self);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
void SoundManager_StopAll(void *self);
void CTestRidingView_PlayArrow(void *self, u8 direction);
void CTestRidingView_SetCourse(void *self, u8 course, u8 isNew);
void CTestRidingView_SetCourseName(void *self, const char *name);

/* Runs one frame of the test ride screen. Left and right (1, 2) change the course, A (0x800) starts the ride, B
 * (0x400) leaves. Returns 0 when the screen is left; startRide tells whether a ride follows. */
s32 CTestRiding_Exec(TestRiding *self) {
    void *padManager;
    u32 seenMask;
    s8 oldCourse;
    s32 direction;
    s32 step;
    s32 course;
    s32 i;

    /* wait for the button animation, then go to the next state */
    if (self->waiting == 1) {
        if (CTestRidingView_IsDecideEnd(self->view) != 0) {
            self->state = self->nextState;
        } else {
            return 1;
        }
    }
    padManager = g_padManager;
    switch (self->state) {
    case 2:
        oldCourse = self->course;
        direction = 0;
        if (Pad_IsRepeat(padManager, gGameData->pad, 1) != 0) {
            /* the 13 courses form a ring */
            self->course--;
            if (self->course < 0) {
                self->course = COURSE_COUNT - 1;
            }
            direction = 0;
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 2) != 0) {
            self->course++;
            if (self->course >= COURSE_COUNT) {
                self->course = 0;
            }
            direction = 1;
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            /* A: stop all sounds and leave after the animation */
            SoundManager_StopAll(gSoundManager);
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            gGameData->testRidingCourse = self->course;
            self->startRide = 1;
            CTestRidingView_PlayDecide(self->view);
            self->waitType = 0;
            self->nextState = 3;
            self->waiting = 1;
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            /* B: forget the course */
            gGameData->testRidingCourse = 0;
            return 0;
        }
        if (oldCourse != self->course) {
            /* new course: play the arrow, then skip closed courses in the same direction */
            CTestRidingView_PlayArrow(self->view, direction);
            step = 0;
            switch (direction) {
            case 0:
                step = -1;
                break;
            case 1:
                step = 1;
                break;
            }
            course = self->course;
            for (i = 0; i < COURSE_COUNT; i++) {
                /* open course found */
                if (self->courseOpen[course]) {
                    break;
                }
                course += step;
                if (course >= COURSE_COUNT) {
                    course = 0;
                } else if (course < 0) {
                    course = COURSE_COUNT - 1;
                }
            }
            self->course = course;
            CTestRidingView_SetCourseName(self->view, self->courseNames[self->course]);
            CTestRidingView_SetCourse(self->view, self->course, self->courseIsNew[self->course] != 0);
            /* clear the NEW bit of the shown course in the save */
            seenMask = ~(1 << sTestRidingCourseIds[self->course]);
            GameData_GetActiveSlot(gGameData)->newCourses &= seenMask;
            gGameData->modified = 1;
            SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
        break;
    case 3:
        return 0;
    }
    return 1;
}
