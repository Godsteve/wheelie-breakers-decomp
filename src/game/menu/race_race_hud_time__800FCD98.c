/* game/menu/race_race_hud_time__800FCD98.c: RaceTimeHud_SetFastestTotal. Belongs to game/menu/race_race_hud_time.c, kept apart because its declarations differ from its neighbours'. */
/* 800FCD98 size 0x158 tested: string +dc, caller stores record +144 | live: called with 10990: Fastest Time "Total" showed 03'03'16 */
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

/* Writes the fastest total time as text. frames is the time in frames (60 per second); it is limited to 0 up to
 * 360000 (100 minutes). */
void RaceTimeHud_SetFastestTotal(RaceTimeHud *self, f32 frames) {
    char number[0x20];
    f32 time;
    s32 minutes;
    s32 seconds;
    s32 hundredths;

    self->fastestTotalText[0] = '\0';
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
    strcat(self->fastestTotalText, number);
}
