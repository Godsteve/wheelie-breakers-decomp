/* game/menu/race_race_hud_time__800FB848.c: RaceTimeHud_Start. Belongs to game/menu/race_race_hud_time.c, kept apart because its declarations differ from its neighbours'. */
/* 800FB848 size 0x510 proven: resets lap strings "%02d'%02d'%02d" */
#include "wb/menu.h"

#pragma push
#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on

typedef struct RaceTimeHud {
    /* 0x0 */ u8 unk0_[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 fadeState;  /* 0 hidden, 1 fade in, 2 shown, 3 fade out */
    /* 0x20 */ u32 lapColor[3];
    /* 0x2C */ u32 totalColor;
    /* 0x30 */ u8 unk30_[0x4];
    /* 0x34 */ f32 fadeFrame;
    /* 0x38 */ u32 fadeColor;  /* RGBA */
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

static inline void SetLapTime(RaceTimeHud *self, s32 lap, f32 frames) {
    char number[0x20];
    f32 time;
    s32 seconds;
    s32 minutes;
    s32 hundredths;
    sprintf(self->lapText[lap], lbl_8025A1E4, self->lapLabel[lap]);
    time = frames;
    if (time > 360000.0f) {
        time = 360000.0f;
    } else if (time < 0.0f) {
        time = 0.0f;
    } else {
        time = time;
    }
    if (time < 360000.0f) {
        minutes = (f32) floor(time / 3600.0f);
        time -= 3600.0f * minutes;
        seconds = (f32) floor(time / 60.0f);
        time -= 60.0f * seconds;
        hundredths = (f32) floor(100.0f * (time / 60.0f));
    } else {
        minutes = 99;
        seconds = 59;
        hundredths = 99;
    }
    sprintf(number, lbl_8025A1E4 + 4, minutes, seconds, hundredths);
    strcat(self->lapText[lap], number);
}

static inline void SetTotalTime(RaceTimeHud *self, f32 frames) {
    char number[0x20];
    f32 time;
    s32 seconds;
    s32 minutes;
    s32 hundredths;

    self->totalText[0] = '\0';
    time = frames;
    if (time > 360000.0f) {
        time = 360000.0f;
    } else if (time < 0.0f) {
        time = 0.0f;
    } else {
        time = time;
    }
    if (time < 360000.0f) {
        minutes = (f32) floor(time / 3600.0f);
        time -= 3600.0f * minutes;
        seconds = (f32) floor(time / 60.0f);
        time -= 60.0f * seconds;
        hundredths = (f32) floor(100.0f * (time / 60.0f));
    } else {
        minutes = 99;
        seconds = 59;
        hundredths = 99;
    }
    sprintf(number, lbl_8025A1E4 + 4, minutes, seconds, hundredths);
    strcat(self->totalText, number);
}

static inline void SetFastestLapTime(RaceTimeHud *self, f32 frames) {
    char number[0x20];
    f32 time;
    s32 seconds;
    s32 minutes;
    s32 hundredths;

    self->fastestLapText[0] = '\0';
    time = frames;
    if (time > 360000.0f) {
        time = 360000.0f;
    } else if (time < 0.0f) {
        time = 0.0f;
    } else {
        time = time;
    }
    if (time < 360000.0f) {
        minutes = (f32) floor(time / 3600.0f);
        time -= 3600.0f * minutes;
        seconds = (f32) floor(time / 60.0f);
        time -= 60.0f * seconds;
        hundredths = (f32) floor(100.0f * (time / 60.0f));
    } else {
        minutes = 99;
        seconds = 59;
        hundredths = 99;
    }
    sprintf(number, lbl_8025A1E4 + 4, minutes, seconds, hundredths);
    strcat(self->fastestLapText, number);
}

static inline void SetFastestTotalTime(RaceTimeHud *self, f32 frames) {
    char number[0x20];
    f32 time;
    s32 seconds;
    s32 minutes;
    s32 hundredths;

    self->fastestTotalText[0] = '\0';
    time = frames;
    if (time > 360000.0f) {
        time = 360000.0f;
    } else if (time < 0.0f) {
        time = 0.0f;
    } else {
        time = time;
    }
    if (time < 360000.0f) {
        minutes = (f32) floor(time / 3600.0f);
        time -= 3600.0f * minutes;
        seconds = (f32) floor(time / 60.0f);
        time -= 60.0f * seconds;
        hundredths = (f32) floor(100.0f * (time / 60.0f));
    } else {
        minutes = 99;
        seconds = 59;
        hundredths = 99;
    }
    sprintf(number, lbl_8025A1E4 + 4, minutes, seconds, hundredths);
    strcat(self->fastestTotalText, number);
}

/* Puts the lap time display in its start state: all times 0, all colours white and the note about a new record
 * switched off. */
void RaceTimeHud_Start(RaceTimeHud *self) {
    s32 i;

    self->unk18 = 0;
    /* the note is off */
    self->fadeState = 0;
    self->fadeFrame = 0.0f;
    self->fadeColor = 0;
    /* three laps */
    for (i = 0; i < 3; i++) {
        SetLapTime(self, i, 0.0f);
        self->lapColor[i] = 0xFFFFFFFF;
    }
    SetTotalTime(self, 0.0f);
    SetFastestLapTime(self, 0.0f);
    SetFastestTotalTime(self, 0.0f);
    self->totalColor = 0xFFFFFFFF;
}

#pragma pop
