/* game/story/menu_storyview__800B8828.c: StoryView_Start. Belongs to game/story/menu_storyview.c, kept apart because its declarations differ from its neighbours'. */
/* 800B8828 size 0x1B8 tested: binds texts by message id and starts the open anims; class name invented | live: off: buttons and texts missing */
#include "wb/story.h"

typedef struct Anm {
    u8 unk0[0x20];
    s32 frameCount;             /* 0x20 */
} Anm;
typedef struct StoryMenuView {
    void *textPanes;            /* 0x000 */
    void *models[3];            /* 0x004 the first two are the buttons */
    void *layoutModels[3];      /* 0x010 */
    Anm *anims[12];             /* 0x01C six per button */
    u8 unk4C[0x58];
    s32 buttonState[3];         /* 0x0A4 0 selected, 1 not selected */
    s32 cursor;                 /* 0x0B0 */
    s32 unkB4;                  /* 0x0B4 */
    s32 visible;                /* 0x0B8 */
    u8 unkBC[0x380];
    const char *texts[28];      /* 0x43C 2-3 help lines, 4-11 titles, 12-27 subtitles */
    char dateText[0x20];        /* 0x4AC when the game was saved */
} StoryMenuView;
typedef struct OSCalendarTime {
    s32 sec;
    s32 min;
    s32 hour;
    s32 mday;
    s32 mon;
    s32 year;
    s32 wday;
    s32 yday;
    s32 msec;
    s32 usec;
} OSCalendarTime;
typedef struct GameData {
    u8 unk0[0x354C];
    s32 storyCursor;            /* 0x354C */
} GameData;
typedef struct SaveSlot {
    u8 unk0[0x9A8];
    s64 saveTime;               /* 0x9A8 */
} SaveSlot;
typedef struct TextId {
    s32 file;
    s32 group;
    s32 id;
} TextId;
typedef struct StoryViewText {
    char unk0[0x27];
    char dateFormat[0x19];
} StoryViewText;
extern const StoryViewText lbl_80255F18;
extern GameData *gGameData;
extern void *gTextData;
extern void *gMenuData;
void StoryView_SetButtonState(StoryMenuView *self, s32 button, s32 state);
void Anm_SetFrame(Anm *anm, f32 frame);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 id);
void MenuData_SetHelpText(void *self, const char *text);
SaveSlot *GameData_GetActiveSlot(GameData *self);
void OSTicksToCalendarTime(s64 ticks, OSCalendarTime *time);
int sprintf(char *dst, const char *format, ...);

/* Brings the story menu to its starting state: buttons, cursor from last time, texts, and the date of the last
 * save as text. */
void StoryView_Start(StoryMenuView *self) {
    s32 i;

    self->unkB4 = 0;
    for (i = 0; i < 2; i++) {
        /* All buttons start idle (1). */
        self->buttonState[i] = 1;
        StoryView_SetButtonState(self, i, 1);
    }
    /* The last cursor is kept in the game data. */
    self->cursor = gGameData->storyCursor;
    StoryView_SetButtonState(self, self->cursor, 0);
    for (i = 0; i < 12; i++) {
        Anm_SetFrame(self->anims[i], self->anims[i]->frameCount);
    }
    {
        /* 0-1 button names, 2-3 help lines, 4-11 titles of the eight chapters, 12-19 and 20-27 their subtitles (for the first and the second way through the story). */
        TextId textIds[28] = {
            {13, 0, 1248},
            {13, 0, 1660},
            {13, 0, 1250},
            {13, 0, 1662},
            {21, 0, 3000},
            {21, 0, 3001},
            {21, 0, 3002},
            {21, 0, 3003},
            {21, 0, 3004},
            {21, 0, 3005},
            {21, 0, 3006},
            {21, 0, 3007},
            {22, 0, 3100},
            {22, 0, 3102},
            {22, 0, 3103},
            {22, 0, 3104},
            {22, 0, 3105},
            {22, 0, 3107},
            {22, 0, 3109},
            {22, 0, 3110},
            {22, 0, 3101},
            {22, 0, 3102},
            {22, 0, 3103},
            {22, 0, 3104},
            {22, 0, 3106},
            {22, 0, 3108},
            {22, 0, 3109},
            {22, 0, 3111},
        };

        if (gTextData != NULL) {
            for (i = 0; i < 28; i++) {
                self->texts[i] = TextData_GetText(gTextData, textIds[i].file, textIds[i].group, textIds[i].id);
            }
        }
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 2]);
    {
        /* Month, day, hour and minute of the last save. */
        OSCalendarTime time;

        OSTicksToCalendarTime(GameData_GetActiveSlot(gGameData)->saveTime, &time);
        sprintf(self->dateText, lbl_80255F18.dateFormat, time.mon, time.mday, time.hour, time.min);
    }
    self->visible = 1;
}
