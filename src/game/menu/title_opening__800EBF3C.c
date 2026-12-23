/* game/menu/title_opening__800EBF3C.c: COpening_UpdateCut. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800EBF3C size 0x2E4 proven: advances frame, switches cut, fades */
#include "wb/menu.h"

/* one cut of the opening, read from _Movie_Text.txt; the names point into that text */
typedef struct OpeningCut {
    /* 0x0000 */ s32 cutNo;
    /* 0x0004 */ s32 lastFrame;
    /* 0x0008 */ char *cameraName;
    /* 0x000C */ char *modelNames[100];
    /* 0x019C */ char *animNames[100];
    /* 0x032C */ s32 modelFileNo[100];
    /* 0x04BC */ char *skyName;
    /* 0x04C0 */ s32 skyFileNo;
    /* 0x04C4 */ char *effectNames[100];
    /* 0x0654 */ char *effectModels[100];
    /* 0x07E4 */ char *effectNodes[100];
    /* 0x0974 */ Vec3f effectOffset[100];
    /* 0x0E24 */ Vec3f effectRotate[100];
    /* 0x12D4 */ s32 effectStart[100];
    /* 0x1464 */ s32 effectFileNo[100];
    /* 0x15F4 */ u8 unk15F4[0x320];
    /* 0x1914 */ s32 captureFrame;
    /* 0x1918 */ s32 crossFadeStart;
    /* 0x191C */ s32 crossFadeEnd;
} OpeningCut; /* size 0x1920 */

/* the three files of one effect */
typedef struct EffectFiles {
    /* 0x0 */ void *bph;
    /* 0x4 */ void *bpc;
    /* 0x8 */ void *tpl;
} EffectFiles;

typedef struct Opening {
    /* 0x0000 */ s32 state;
    /* 0x0004 */ void *archive;
    /* 0x0008 */ void *movieText;
    /* 0x000C */ void **modelFiles;
    /* 0x0010 */ void **cutFiles;
    /* 0x0014 */ EffectFiles *effectFiles;
    /* 0x0018 */ s32 modelFileCount;
    /* 0x001C */ s32 effectFileCount;
    /* 0x0020 */ OpeningCut *cuts;
    /* 0x0024 */ s32 cutIndex;
    /* 0x0028 */ s32 cutCount;
    /* 0x002C */ s32 frame;
    /* 0x0030 */ void *sceneRes;
    /* 0x0034 */ u8 unk34[0x1A94];
    /* 0x1AC8 */ void **effectHandles;
    /* 0x1ACC */ void *effects[100];
    /* 0x1C5C */ s32 bgmHandle;
    /* 0x1C60 */ u8 isSkipping;
    /* 0x1C64 */ s32 skipTimer;
    /* 0x1C68 */ u8 fadeAlpha;
} Opening;

void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *File_GetData(void *self);
u32 File_GetSize(void *self);
extern void *g_sceneManager;
extern void *gSoundManager;
extern void *gGameData;

typedef struct SystemState {
    /* 0x00 */ u8 unk0[0x11];
    /* 0x11 */ u8 unk11;  /* set while the opening runs */
} SystemState;
extern SystemState *g_system;
typedef struct PadManager PadManager;
s32 Pad_IsTrig(PadManager *pads, s32 pad, s32 button);
void COpening_ReleaseCut(Opening *self);
void COpening_SetupCut(Opening *self, s32 cutIndex);
void COpening_SetupScene(Opening *self, s32 cutIndex);
void COpening_UpdateScene(Opening *self, s32 cutIndex);
void SceneManager_SetFadeEnabled(void *self, s32 enabled);
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 a);
void SceneManager_RequestCapture(void *self);
void SceneManager_SetCaptureDraw(void *self, s32 enabled, u8 alpha);
void SoundManager_StopAll(void *self);
void SoundManager_Stop(void *self, s32 *handle, s32 fadeFrames);
extern PadManager *g_padManager;

/* Runs one frame of the opening demo: changes to the next cut, updates the scene, controls the cross-fade
 * between cuts and lets the player skip the demo with A. */
void COpening_UpdateCut(Opening *self) {
    PadManager *pads;
    s32 isPressed;
    s32 pad;

    /* end of this cut */
    if (self->frame > self->cuts[self->cutIndex].lastFrame) {
        self->cutIndex++;
        /* that was the last cut: finished */
        if (self->cutIndex >= self->cutCount) {
            self->state = 5;
            SceneManager_SetFadeEnabled(g_sceneManager, 0);
            SoundManager_StopAll(gSoundManager);
            g_system->unk11 = 0;
        } else {
            /* set up the next cut */
            COpening_ReleaseCut(self);
            COpening_SetupCut(self, self->cutIndex);
            COpening_SetupScene(self, self->cutIndex);
            self->frame = 0;
        }
    }
    COpening_UpdateScene(self, self->cutIndex);
    /* keep a copy of the screen for the cross-fade */
    if (self->frame == self->cuts[self->cutIndex].captureFrame) {
        SceneManager_RequestCapture(g_sceneManager);
    }
    /* cross-fade: the kept picture is drawn over the new cut and becomes transparent */
    SceneManager_SetCaptureDraw(g_sceneManager, 0, 0);
    if (self->cuts[self->cutIndex].crossFadeStart <= self->frame && self->cuts[self->cutIndex].crossFadeEnd >= self->frame) {
        f32 length = self->cuts[self->cutIndex].crossFadeEnd - self->cuts[self->cutIndex].crossFadeStart;
        f32 elapsed = self->frame - self->cuts[self->cutIndex].crossFadeStart;

        u8 alpha;
        alpha = 255.0f * (1.0f - elapsed / length);

        SceneManager_SetCaptureDraw(g_sceneManager, 1, alpha);
    }
    /* skipped: fade to white for 15 frames, then finish */
    if (self->isSkipping) {
        self->skipTimer--;
        self->fadeAlpha = 255.0f * (15 - self->skipTimer) / 15.0f;
        SceneManager_SetFadeColor(g_sceneManager, 255, 255, 255, self->fadeAlpha);
        if (self->skipTimer == 0) {
            self->state = 5;
            SceneManager_SetFadeEnabled(g_sceneManager, 0);
            SoundManager_StopAll(gSoundManager);
            g_system->unk11 = 0;
        }
    }
    /* A on any controller skips */
    pads = g_padManager;
    isPressed = 0;
    for (pad = 0; pad < 4; pad++) {
        if (!self->isSkipping && Pad_IsTrig(pads, pad, 0x800)) {
            isPressed = 1;
            break;
        }
    }
    if (isPressed) {
        /* start the fade and fade out the music */
        self->isSkipping = 1;
        self->skipTimer = 15;
        self->fadeAlpha = 0;
        SceneManager_SetFadeEnabled(g_sceneManager, 1);
        SceneManager_SetFadeColor(g_sceneManager, 255, 255, 255, self->fadeAlpha);
        SoundManager_Stop(gSoundManager, &self->bgmHandle, 15);
    }
    self->frame++;
}
