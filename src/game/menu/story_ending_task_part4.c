/* game/menu/story_ending_task_part4.c  0x800E44A0-0x800E47D0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800E44A0 size 0x330 tested: states fade in, play, fade out; sound 4 | live: credits running, song forced to over: with it off the roll goes on, with it on it fades out and ends within 3 s. Names scroll without it (Draw does that */
typedef struct StaffRoll {
    /* 0x0 */ s32 state;  /* 0 start, 1 fade in, 2 roll, 3 fade out, 4 end */
    /* 0x4 */ s32 nextState;
    /* 0x8 */ f32 fadeFrame;
    /* 0xC */ u8 unkC_[0x20];
    /* 0x2C */ void *anms[3];
    /* 0x38 */ u8 unk38_[0x1C];
    /* 0x54 */ u8 sound[4];
} StaffRoll;

extern void *g_sceneManager;
extern void *gGameData;
extern void *gSoundManager;
extern void *gPadErrTask;
typedef struct PadManager PadManager;
extern PadManager *g_padManager;
extern f32 lbl_803B2FA8;
f64 floor(f64 x);
void Anm_Restart(void *self);
s32 Pad_IsTrig(PadManager *self, s32 pad, s32 button);
s32 GameData_CheckFlag880(void *self, s32 flag);
void SoundManager_Play(void *self, s32 sound, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
s32 SoundManager_IsPlaying(void *self, void *handle);
void SoundManager_Stop(void *self, void *handle, s32 fadeFrames);
void SceneManager_SetFadeEnabled(void *self, s32 enabled);
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 a);
void CPadErrTask_SetWatch(void *self, s32 pad, s32 watch);

/* Runs one frame of the staff roll. state: 0 start music and animations, 1 fade in, 2 wait for the end of the
 * music, 3 fade out, 4 finish. Returns 0 when it is over, otherwise 1. */
s32 CStaffRoll_Exec(StaffRoll *self) {
        s32 i;
    s32 j;
    s32 alpha;
    s32 fadeAlpha;
    s32 isEnd;
    
    if (self->state != self->nextState) {
        self->state = self->nextState;
    }
    switch (self->state) {
    /* start with a black screen */
    case 0: {
        void *scene;

        SoundManager_Play(gSoundManager, 4, self->sound, 0, 0, lbl_803B2FA8, 1.0f);
        scene = g_sceneManager;
        SceneManager_SetFadeEnabled(scene, 1);
        SceneManager_SetFadeColor(scene, 0, 0, 0, 0xFF);
        self->fadeFrame = 0.0f;
        for (i = 0; i < 3; i++) {
            Anm_Restart(self->anms[i]);
        }
        for (j = 0; j < 4; j++) {
            /* no controller error messages during the staff roll */
            CPadErrTask_SetWatch(gPadErrTask, j, 0);
        }
        self->nextState = 1;
        break;
    }
    case 1: {
        void *scene = g_sceneManager;

        /* fade in for 60 frames */
        self->fadeFrame += 1.0f;
        if (self->fadeFrame > 60.0f) {
            self->fadeFrame = 60.0f;
        }
        alpha = (f32) floor(0.5f + 255.0f * (60.0f - self->fadeFrame) / 60.0f);
        SceneManager_SetFadeEnabled(scene, 1);
        SceneManager_SetFadeColor(scene, 0, 0, 0, alpha);
        if (self->fadeFrame >= 60.0f) {
            self->nextState = 2;
        }
        break;
    }
    case 2: {
        void *gameData = gGameData;

        /* the staff roll lasts as long as its music */
        isEnd = 1;
        if (SoundManager_IsPlaying(gSoundManager, self->sound)) {
            isEnd = 0;
        }
        /* A skips the rest, but only when one of these bits is set in the game data */
        if (GameData_CheckFlag880(gameData, 0x8400) && Pad_IsTrig(g_padManager, 0, 0x800)) {
            isEnd = 1;
        }
        if (isEnd) {
            void *scene = g_sceneManager;

            SceneManager_SetFadeEnabled(scene, 1);
            SceneManager_SetFadeColor(scene, 0, 0, 0, 0);
            self->nextState = 3;
            self->fadeFrame = 0.0f;
        }
        break;
    }
    case 3: {
        void *scene = g_sceneManager;

        self->fadeFrame += 1.0f;
        if (self->fadeFrame > 60.0f) {
            self->fadeFrame = 60.0f;
        }
        /* fade out for 60 frames */
        fadeAlpha = (f32) floor(0.5f + 255.0f * (1.0f - (60.0f - self->fadeFrame) / 60.0f));
        SceneManager_SetFadeEnabled(scene, 1);
        SceneManager_SetFadeColor(scene, 0, 0, 0, fadeAlpha);
        if (self->fadeFrame >= 60.0f) {
            SoundManager_Stop(gSoundManager, self->sound, 0);
            self->nextState = 4;
        }
        break;
    }
    case 4:
        /* finished: watch the player's controller again */
        SceneManager_SetFadeEnabled(g_sceneManager, 0);
        self->nextState = 5;
        CPadErrTask_SetWatch(gPadErrTask, M2C_FIELD(gGameData, s32 *, 0x7B38), 1);
        return 0;
    }
    return 1;
}
