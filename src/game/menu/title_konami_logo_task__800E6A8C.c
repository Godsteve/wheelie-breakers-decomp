/* game/menu/title_konami_logo_task__800E6A8C.c: CKonamiLogo_ExecMain. Belongs to game/menu/title_konami_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E6A8C size 0x2EC tested: A button skips, OSGetTime timer | live: logo task created with it off: no logo for 5 s and 275 calls; on: the KONAMI logo fades in, fades out and the opening loads; called from Exec only */
#include "wb/menu.h"

#pragma use_lmw_stmw off
#define OS_BUS_CLOCK (*(u32 *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4) /* ticks of OSGetTime per second */

typedef struct GameData {
    /* 0x0000 */ u8 unk0[0x7B37];
    /* 0x7B37 */ u8 canSkip;
} GameData;

typedef struct KonamiLogo {
    /* 0x00 */ void *menuCommon;
    /* 0x04 */ void **view;  /* first field: model */
    /* 0x08 */ u8 unk8[0xC];
    /* 0x14 */ s32 phase;    /* one second each */
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 isFadeIn;
    /* 0x20 */ s32 isFadeOut;
    /* 0x24 */ s32 isSkipEnabled;
    /* 0x28 */ u8 alpha;
    /* 0x2C */ s32 isSkipped;
} KonamiLogo;

extern GameData *gGameData;
extern void *g_padManager;
extern void *g_graphics;
extern u64 sKonamiLogoTimePrev;
extern s64 sKonamiLogoTimeSum;
extern s32 lbl_803B1FF0;
s64 OSGetTime(void);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
void CLwGraphics_SetClearColor(void *self, u8 r, u8 g, u8 b);
void Model_SetAlpha(void *self, u8 alpha);

/* Runs one frame of the KONAMI logo, measured in real time. phase counts whole seconds: fade in for one second,
 * then shown, fade out from phase 3 to 4. A skips the logo when that is allowed. Returns 0 when it is over. */
s32 CKonamiLogo_ExecMain(KonamiLogo *self) {
    void *pads = g_padManager;
    u64 time;
    s32 result;

    /* A on any of the four controllers */
    if (self->isSkipEnabled) {
        s32 isSkipped = 0;
        s32 i;

        for (i = 0; i < 4; i++) {
            if (Pad_IsTrig(pads, i, 0x800)) {
                if (gGameData->canSkip) {
                    isSkipped = 1;
                    self->isSkipped = 1;
                }
                break;
            }
        }
        if (isSkipped && !self->isFadeOut) {
            /* skip: go to the fade out at once */
            self->phase = 3;
            sKonamiLogoTimeSum = 0;
            self->isFadeIn = 0;
            self->isFadeOut = 1;
        }
    }
    /* add the time since the last frame */
    time = OSGetTime();
    sKonamiLogoTimeSum += time - sKonamiLogoTimePrev;
    sKonamiLogoTimePrev = time;
    /* skipping is allowed after half a second, and only if the game data says so */
    if ((self->phase >= 1 || (self->phase == 0 && sKonamiLogoTimeSum >= OS_TIMER_CLOCK / 2)) && gGameData->canSkip) {
        self->isSkipEnabled = 1;
    }
    /* one second has passed */
    if (sKonamiLogoTimeSum >= OS_TIMER_CLOCK) {
        sKonamiLogoTimeSum = 0;
        lbl_803B1FF0 = 0;
        self->phase++;
    }
    /* time for the fade out */
    if (self->phase >= 3) {
        self->isFadeIn = 0;
        self->isFadeOut = 1;
    }
    result = 1;
    if (self->isFadeIn) {
        /* fade in */
        self->alpha = 255.0f * ((f32)sKonamiLogoTimeSum / OS_TIMER_CLOCK);
        if (self->phase == 1) {
            self->isFadeIn = 0;
            self->alpha = 255;
        }
        Model_SetAlpha(*self->view, self->alpha);
    } else if (self->isFadeOut) {
        /* fade out to a black screen */
        CLwGraphics_SetClearColor(g_graphics, 0, 0, 0);
        self->alpha = 255.0f * (1.0f - (f32)sKonamiLogoTimeSum / OS_TIMER_CLOCK);
        if (self->phase == 4) {
            self->alpha = 0;
            self->isFadeOut = 0;
            result = 0;
        }
        Model_SetAlpha(*self->view, self->alpha);
    }
    return result;
}
