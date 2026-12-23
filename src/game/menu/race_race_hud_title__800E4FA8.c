/* game/menu/race_race_hud_title__800E4FA8.c: RaceTitleHud_SetCourseName. Belongs to game/menu/race_race_hud_title.c, kept apart because its declarations differ from its neighbours'. */
/* 800E4FA8 size 0x98 tested: +28 text by course, table 80258608 is the 13 course names | live: args 0,1,2,3,5 gave Duel Stadium, Pipeline, City - Bay Area, Facility, City - Suburbs at the top; original value City - Midtown on tha */
#include "wb/menu.h"

typedef struct TextKey {
    s32 bank;
    s32 group;
    s32 id;
} TextKey;

typedef struct CourseTextTable {
    TextKey keys[13];
} CourseTextTable;

typedef struct RaceTitleHud {
    /* 0x0 */ u8 unk0_[0x28];
    /* 0x28 */ const char *courseName;
} RaceTitleHud;

extern const CourseTextTable sRaceTitleCourseNameText;
extern void *gTextData;
const char *TextData_GetText(void *self, s32 bank, s32 group, s32 id);

/* Sets the course name of the race title. A negative course number removes the name. */
void RaceTitleHud_SetCourseName(RaceTitleHud *self, s32 course) {
    if (course >= 0) {
        CourseTextTable table = sRaceTitleCourseNameText;

        self->courseName = TextData_GetText(gTextData, table.keys[course].bank, table.keys[course].group, table.keys[course].id);
    } else {
        self->courseName = NULL;
    }
}
