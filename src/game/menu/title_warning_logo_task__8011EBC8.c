/* game/menu/title_warning_logo_task__8011EBC8.c: CWarningLogo_ExecMain. Belongs to game/menu/title_warning_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011EBC8 size 0x2C4 proven: A skips after 6, OSGetTime timer */
#include "wb/menu.h"

typedef long long OSTime;

typedef struct CWarningLogo {
    void *file;
    void **view;        /* the view holds only its model */
    s32 isRunning;
    s32 unkC;
    s32 unk10;
    s32 time;           /* 0x14 seconds on the screen */
    s32 unk18;
    s32 isFadingIn;     /* 0x1C */
    s32 isFadingOut;    /* 0x20 */
    s32 canSkip;        /* 0x24 A ends the screen */
    u8 alpha;           /* 0x28 */
} CWarningLogo;

typedef struct GameDataBoot {
    u8 unk0[0x7B37];
    u8 isSaveRead;      /* 0x7B37 */
} GameDataBoot;

extern void *g_padManager;
extern GameDataBoot *gGameData;
extern OSTime sWarningLogoTimePrev;
extern OSTime sWarningLogoTimeSum;
extern s32 lbl_803B2088;
OSTime OSGetTime(void);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
void Model_SetAlpha(void *model, u8 alpha);

#define OS_TIMER_CLOCK (*(u32 *)0x800000F8 / 4)

/* Shows the picture that says that an extension controller is required: fades it in for one second and out again
 * after six. It can be skipped with A when the byte +0x7B37 of gGameData is set (probably: the save file was
 * read) and half a second has passed. Returns 0 when the picture is gone, else 1. time counts whole seconds. */
s32 CWarningLogo_ExecMain(CWarningLogo *self) {
    void *padManager = g_padManager;
    s32 isShown;
    s32 isPressed;
    s32 pad;
    OSTime now;

    /* A on any of the four pads starts the fade out at once */
    if (self->canSkip) {
        isPressed = 0;
        for (pad = 0; pad < 4; pad++) {
            if (Pad_IsTrig(padManager, pad, 0x800)) {
                isPressed = 1;
                break;
            }
        }
        if (isPressed && !self->isFadingOut) {
            self->time = 6;
            sWarningLogoTimeSum = 0;
            self->isFadingIn = 0;
            self->isFadingOut = 1;
        }
    }
    /* add the real time since the last frame */
    now = OSGetTime();
    sWarningLogoTimeSum += now - sWarningLogoTimePrev;
    sWarningLogoTimePrev = now;
    /* half a second must have passed before the picture can be skipped */
    if (self->time >= 1 || (self->time == 0 && sWarningLogoTimeSum >= OS_TIMER_CLOCK / 2)) {
        if (gGameData->isSaveRead) {
            self->canSkip = 1;
        }
    }
    /* a whole second is over */
    if (sWarningLogoTimeSum >= OS_TIMER_CLOCK) {
        sWarningLogoTimeSum = 0;
        lbl_803B2088 = 0;
        self->time++;
    }
    /* time to go */
    if (self->time >= 6) {
        self->isFadingIn = 0;
        self->isFadingOut = 1;
    }
    isShown = 1;
    if (self->isFadingIn) {
        /* fade in during the first second */
        self->alpha = 255.0f * ((f32)sWarningLogoTimeSum / (f32)OS_TIMER_CLOCK);
        if (self->time == 1) {
            self->isFadingIn = 0;
            self->alpha = 255;
        }
        Model_SetAlpha(self->view[0], self->alpha);
    } else if (self->isFadingOut) {
        /* fade out during the seventh second */
        self->alpha = 255.0f * (1.0f - (f32)sWarningLogoTimeSum / (f32)OS_TIMER_CLOCK);
        if (self->time == 7) {
            self->alpha = 0;
            isShown = 0;
            self->isFadingOut = 0;
        }
        Model_SetAlpha(self->view[0], self->alpha);
    }
    return isShown;
}
