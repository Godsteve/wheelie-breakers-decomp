/* game/menu/race_race_hud_time__800FC958.c: RaceTimeHud_SetLapTime. Belongs to game/menu/race_race_hud_time.c, kept apart because its declarations differ from its neighbours'. */
/* 800FC958 size 0x190 proven: row a1 at +3c, time argument */
#include "wb/menu.h"

typedef struct RaceTimeHud {
    /* 0x0 */ u8 unk0_[0x3C];
    /* 0x3C */ char lapText[3][0x20];
    /* 0x9C */ char totalText[0x20];
    /* 0xBC */ char fastestLapText[0x20];
    /* 0xDC */ char fastestTotalText[0x20];
    /* 0xFC */ u8 unkFC_[0x14];
    /* 0x110 */ const char *lapLabel[3];
} RaceTimeHud;

extern const char lbl_8025A1E4[]; /* "%s ", then "%02d'%02d'%02d" at +4 */
int sprintf(char *buffer, const char *format, ...);
char *strcat(char *dst, const char *src);
f64 floor(f64 x);

/* Writes the time of one lap as text. frames is the time in frames (60 per second); it is limited to 0 up to
 * 360000 (100 minutes). The text starts with the label of the lap. */
void RaceTimeHud_SetLapTime(RaceTimeHud *self, s32 lap, f32 frames) {
    char number[0x20];
    f32 time;
    s32 minutes;
    s32 seconds;
    s32 hundredths;
    char *text = self->lapText[lap];

    sprintf(text, lbl_8025A1E4, self->lapLabel[lap]);
    /* keep the time in the range that can be shown */
    time = frames > 360000.0f ? 360000.0f : frames < 0.0f ? 0.0f : frames;
    if (time < 360000.0f) {
        /* split into minutes (3600 frames), seconds (60 frames) and hundredths */
        minutes = (f32) floor(time / 3600.0f);
        time -= 3600.0f * minutes;
        seconds = (f32) floor(time / 60.0f);
        time -= 60.0f * seconds;
        hundredths = (f32) floor(100.0f * (time / 60.0f));
    } else {
        /* too long: show the highest time */
        minutes = 99;
        seconds = 59;
        hundredths = 99;
    }
    sprintf(number, lbl_8025A1E4 + 4, minutes, seconds, hundredths);
    strcat(text, number);
}
