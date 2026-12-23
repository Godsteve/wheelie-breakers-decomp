/* game/menu/system_error_window__8011CE40.c: CErrorWindow_Exec. Belongs to game/menu/system_error_window.c, kept apart because its declarations differ from its neighbours'. */
/* 8011CE40 size 0x204 proven: left/right over button count +88, A decides */
#include "wb/menu.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" {
typedef struct AnmSet AnmSet;

typedef struct ErrorWindow {
    void *models[5];            /* 0x00 button 1, button 2, window, two help pictures */
    AnmSet *anmSets[6];         /* 0x14 chosen, normal and decided, for each of the two buttons */
    void *layoutModel;          /* 0x2C */
    CTextPaneSet *panes[4];     /* 0x30 */
    Vec3f pos[5];               /* 0x40 */
    Vec3f scale;                /* 0x7C x is 0.75 in widescreen */
    s32 buttonCount;            /* 0x88 */
    const char *message;        /* 0x8C */
    const char *buttonTexts[2]; /* 0x90 */
    s32 cursor;                 /* 0x98 */
    s32 state;                  /* 0x9C 0 choose, 1 decided */
} ErrorWindow;

extern void *g_padManager;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8;  /* 1.0f, default volume */
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 a, s32 b, f32 volume, f32 pitch);
void AnmSet_Attach(AnmSet *self, void *model);
void AnmSet_Restart(AnmSet *self);
s32 AnmSet_IsEnd(AnmSet *self);

/* Runs the error window for one frame with the given pad. Returns 0 while nothing is chosen, else the number of
 * the button from 1. A window without buttons never returns anything but 0. */
s32 CErrorWindow_Exec(ErrorWindow *self, s32 pad) {
    void *padManager;
    s32 result = 0;

    if (self->state == 0) {
        padManager = g_padManager;

        if (self->buttonCount > 0) {
            /* left and right move the cursor and go round at the ends */
            s32 oldCursor = self->cursor;

            if (Pad_IsRepeat(padManager, pad, 1) != 0) {
                if (--self->cursor < 0) {
                    self->cursor = self->buttonCount - 1;
                }
            } else if (Pad_IsRepeat(padManager, pad, 2) != 0) {
                if (++self->cursor >= self->buttonCount) {
                    self->cursor = 0;
                }
            }
            if (self->cursor != oldCursor) {
                /* give each button its chosen or normal animation */
                if (self->cursor == 0) {
                    AnmSet_Attach(self->anmSets[0], self->models[0]);
                    AnmSet_Attach(self->anmSets[4], self->models[1]);
                    AnmSet_Restart(self->anmSets[0]);
                    AnmSet_Restart(self->anmSets[4]);
                } else {
                    AnmSet_Attach(self->anmSets[1], self->models[0]);
                    AnmSet_Attach(self->anmSets[3], self->models[1]);
                    AnmSet_Restart(self->anmSets[1]);
                    AnmSet_Restart(self->anmSets[3]);
                }
                SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
            /* A: play the "decided" animation of the button */
            if (Pad_IsTrig(padManager, pad, 0x800) != 0) {
                self->state = 1;
                if (self->cursor == 0) {
                    AnmSet_Attach(self->anmSets[2], self->models[0]);
                    AnmSet_Restart(self->anmSets[2]);
                } else {
                    AnmSet_Attach(self->anmSets[5], self->models[1]);
                    AnmSet_Restart(self->anmSets[5]);
                }
                SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        }
    } else if (self->state == 1) {
        /* the answer is given when that animation has ended */
        if (self->cursor == 0 ? AnmSet_IsEnd(self->anmSets[2]) : AnmSet_IsEnd(self->anmSets[5])) {
            result = self->cursor + 1;
        }
    }
    return result;
}
}
#pragma cplusplus reset
