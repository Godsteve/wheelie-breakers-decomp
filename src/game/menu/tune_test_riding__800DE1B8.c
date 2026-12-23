/* game/menu/tune_test_riding__800DE1B8.c: CTestRiding_WaitLoad. Belongs to game/menu/tune_test_riding.c, kept apart because its declarations differ from its neighbours'. */
/* 800DE1B8 size 0x2BC tested: polls, titles, creates view | live: once at the start, then title, help, first course name and picture are there */
#include "wb/menu.h"

#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct TextRef {
    /* 0x0 */ s32 file;
    /* 0x4 */ s32 group;
    /* 0x8 */ s32 index;
} TextRef; /* size 0xC */
#define COURSE_COUNT 13

typedef struct SaveSlot {
    /* 0x000 */ u8 unk0[0x89C];
    /* 0x89C */ u32 openCourses; /* one bit per course id */
    /* 0x8A0 */ u8 unk8A0[0x114];
    /* 0x9B4 */ u32 newCourses;
} SaveSlot;

typedef struct GameDataRiding {
    /* 0x0000 */ u8 unk0[0x7B35];
    /* 0x7B35 */ u8 modified;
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
    /* 0x10 */ const char *courseNames[COURSE_COUNT];
    /* 0x44 */ u8 courseIsNew[COURSE_COUNT];
    /* 0x51 */ u8 courseOpen[COURSE_COUNT];
    /* 0x60 */ const char *title;
    /* 0x64 */ const char *helpText;
} TestRiding;

typedef struct CourseTextTable {
    TextRef refs[COURSE_COUNT];
} CourseTextTable;

extern const CourseTextTable lbl_802580C0;
extern s32 sTestRidingCourseIds[];
extern GameDataRiding *gGameData;
extern void *gTextData;
extern void *gFontMgr;
void *memset(void *dst, s32 value, u32 size);
void *operator_new(u32 size, s32 heap);
void MenuData_Update(void *self);
u32 MenuData_IsReady(void *self);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpText(void *self, const char *text);
u32 TextData_IsReady(void *self);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
u32 FontMgr_IsFontLoaded(void *self, s32 font);
SaveSlot *GameData_GetActiveSlot(void *self);
void *CTestRidingView_ctor(void *self);
void CTestRidingView_SetCourse(void *self, u8 course, u8 isNew);
void CTestRidingView_SetCourseName(void *self, const char *name);

static inline s32 CTestRiding_IsLoaded(TestRiding *self) {
    void *textData = gTextData;
    void *fontMgr = gFontMgr;
    s32 ready;

    MenuData_Update(self->menuData);
    ready = 0;
    if (TextData_IsReady(textData) == 1 && MenuData_IsReady(self->menuData) == 1
        && FontMgr_IsFontLoaded(fontMgr, 1) == 1 && FontMgr_IsFontLoaded(fontMgr, 2) == 1) {
        ready = 1;
    }
    return ready;
}

/* Waits for the files of the test ride screen and then builds it: texts, view, course names and the lists of
 * open and new courses. Returns 1 when ready, 0 while loading. */
s32 CTestRiding_WaitLoad(TestRiding *self) {
    if (CTestRiding_IsLoaded(self)) {
        void *view;
        SaveSlot *slot;
        
        u32 seenMask;
        s32 course;
        s32 i;

        /* title and help line */
        self->title = TextData_GetText(gTextData, 0x11, 0, 0x584);
        self->helpText = TextData_GetText(gTextData, 0x11, 0, 0x5D9);
        MenuData_SetTitle(self->menuData, self->title);
        MenuData_SetHelpText(self->menuData, self->helpText);
        view = operator_new(0x68, 1);
        if (view != NULL) {
            view = CTestRidingView_ctor(view);
        }
        self->view = view;
        {
            CourseTextTable table;
            /* names of the 13 courses */
            table = lbl_802580C0;

            for (i = 0; i < COURSE_COUNT; i++) {
                self->courseNames[i] = TextData_GetText(gTextData, table.refs[i].file, table.refs[i].group, table.refs[i].index);
            }
        }
        memset(self->courseIsNew, 0, sizeof(self->courseIsNew));
        memset(self->courseOpen, 0, sizeof(self->courseOpen));
        slot = GameData_GetActiveSlot(gGameData);
        for (i = 0; i < COURSE_COUNT; i++) {
            /* the table gives the course id, which is also the bit number in the save */
            if (slot->openCourses & (1 << sTestRidingCourseIds[i])) {
                self->courseOpen[i] = 1;
            }
            if (slot->newCourses & (1 << sTestRidingCourseIds[i])) {
                self->courseIsNew[i] = 1;
            }
        }
        /* start at the last course; go on to the next open one if needed */
        course = self->course;
        for (i = 0; i < COURSE_COUNT; i++) {
            if (self->courseOpen[course]) {
                break;
            }
            course++;
            if (course >= COURSE_COUNT) {
                course = 0;
            }
        }
        self->course = course;
        CTestRidingView_SetCourseName(self->view, self->courseNames[self->course]);
        CTestRidingView_SetCourse(self->view, self->course, self->courseIsNew[self->course]);
        /* the shown course has been seen: clear its NEW bit in the save */
        seenMask = ~(1 << sTestRidingCourseIds[self->course]);
        GameData_GetActiveSlot(gGameData)->newCourses &= seenMask;
        gGameData->modified = 1;
        self->state = 2;
        return 1;
    }
    return 0;
}
#pragma pop
