/* game/menu/story_prologue_task_part2.c  0x800D4804-0x800D4A6C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800D4804 size 0x268 tested: scrolls lines, skip with A, fade; returns 0 at end | live: =1: text stands still and A is ignored */
typedef struct GameDataPad {
    /* 0x0000 */ u8 unk0[0x7B35];
    /* 0x7B35 */ u8 modified;
    /* 0x7B36 */ u8 player;
    /* 0x7B37 */ u8 unk7B37;
    /* 0x7B38 */ s32 pad;
} GameDataPad;

extern GameDataPad *gGameData;
extern void *g_padManager;
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_HasClassic(void *self, s32 pad);

typedef struct PrologueLine {
    /* 0x00 */ s32 text;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ s32 visible;
    /* 0x10 */ s32 unk10;
} PrologueLine; /* size 0x14 */

typedef struct Prologue {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ PrologueLine *lines;
    /* 0x08 */ s32 lineCount;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ void *background;
    /* 0x14 */ u8 unk14[0x20];
    /* 0x34 */ s32 holdFrames;
    /* 0x38 */ u8 state;
    /* 0x3C */ s32 fadeAlpha;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ u32 bgmHandle;
} Prologue;

extern void *gSoundManager;
extern void *g_sceneManager;
void SoundManager_Stop(void *self, u32 *handle, s32 fadeFrames);
void SceneManager_SetFadeEnabled(void *self, s32 enabled);
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 a);
void Model_SetAlpha(void *self, u8 alpha);

/* Runs one frame of the story prologue. State 0 scrolls the text, state 1 fades to black. Returns 0 when the
 * prologue is over, otherwise 1. */
s32 CPrologue_Exec(Prologue *self) {
    PrologueLine *lastLine;
    void *sceneManager;
    s32 i;

    switch (self->state) {
    case 1:
        /* fade out; the screen is black at 255 */
        self->fadeAlpha += 2;
        if (self->fadeAlpha >= 255) {
            self->fadeAlpha = 255;
        }
        SceneManager_SetFadeColor(g_sceneManager, 0, 0, 0, self->fadeAlpha);
        if (self->fadeAlpha >= 255) {
            return 0;
        }
        /* fallthrough */
    case 0:
        /* A skips the prologue: stop the music and start the fade */
        if (Pad_IsTrig(g_padManager, gGameData->pad, 0x800) != 0) {
            SoundManager_Stop(gSoundManager, &self->bgmHandle, 127);
            self->bgmHandle = 0;
            if (self->state != 1) {
                self->fadeAlpha = 0;
                sceneManager = g_sceneManager;
                SceneManager_SetFadeEnabled(sceneManager, 1);
                SceneManager_SetFadeColor(sceneManager, 0, 0, 0, self->fadeAlpha);
                self->state = 1;
            }
        }
        /* wait before the text moves; in the last 30 frames the background changes from full to half strength */
        if (self->holdFrames > 0) {
            self->holdFrames--;
            if (self->holdFrames < 30) {
                Model_SetAlpha(self->background, (s32)(128.0f * (self->holdFrames / 30.0f) + 128.0f));
            }
            return 1;
        }
        lastLine = &self->lines[self->lineCount - 1];
        /* the last paragraph is almost at the top: stop the music */
        if (lastLine->y <= 20.0f && self->state == 0 && self->bgmHandle != 0) {
            SoundManager_Stop(gSoundManager, &self->bgmHandle, 127);
            self->bgmHandle = 0;
        }
        /* all text has left the screen: start the fade */
        if (lastLine->visible == 0) {
            if (self->state != 1) {
                self->fadeAlpha = 0;
                sceneManager = g_sceneManager;
                SceneManager_SetFadeEnabled(sceneManager, 1);
                SceneManager_SetFadeColor(sceneManager, 0, 0, 0, self->fadeAlpha);
                self->state = 1;
            }
            return 1;
        }
        for (i = 0; i < self->lineCount; i++) {
            /* scroll up half a pixel per frame */
            self->lines[i].y += -0.5f;
        }
        break;
    }
    return 1;
}
