/* game/menu/race_race_card_motion_part2.c  0x800E1DC0-0x800E217C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800E1DC0 size 0x3BC tested: frame counter +48 against end frame param+2, timed sounds and effects | live: off: frame counter +48 stays 0 and no effect; on: it counts (35 after 0.6 s) and the pillars appear */
#pragma use_lmw_stmw off
/* what one race card shows and plays (0x108 bytes read here) */
typedef struct CardMotionParam {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 length;
    /* 0x04 */ u8 unk4[0x14];
    /* 0x18 */ s16 soundIds[6];
    /* 0x24 */ s16 soundFrames[6][10];
    /* 0x9C */ s16 effectNo[2];
    /* 0xA0 */ u8 unkA0[4];
    /* 0xA4 */ s16 effectFrames[2][10];
    /* 0xCC */ Vec3f effectOffset[2];
    /* 0xE4 */ f32 effectScale[2];
    /* 0xEC */ s16 modelNo;
    /* 0xEE */ s16 unkEE;
    /* 0xF0 */ s16 modelFrame;
    /* 0xF2 */ u8 unkF2[0xE];
    /* 0x100 */ f32 modelScale;
} CardMotionParam;

typedef struct CardMotion {
    /* 0x00 */ void *resource;
    /* 0x04 */ CardMotionParam *param;
    /* 0x08 */ void *effects[2];
    /* 0x10 */ void *model;
    /* 0x14 */ void *anims;
    /* 0x18 */ f32 modelMtx[3][4];
    /* 0x48 */ s32 frame;
    /* 0x4C */ u8 unk4C[0x10];
    /* 0x5C */ u8 effectActive[2];
    /* 0x5E */ u8 unk5E[2];
    /* 0x60 */ s32 soundHandles[4];
    /* 0x70 */ u8 soundsPlaying;
    /* 0x71 */ u8 soundsEnabled;
    /* 0x72 */ u8 unk72[2];
    /* 0x74 */ f32 modelScale;
    /* 0x78 */ u8 unk78;
} CardMotion;
void SoundManager_Stop(void *self, s32 *handle, s32 fadeFrames);
s32 SoundManager_IsPlaying(void *self, s32 *handle);
void SoundManager_SetPosition(void *self, s32 *handle, const Vec3f *pos);
void SoundManager_SetFxSend(void *self, s32 *handle, s32 mode);
void SoundManager_Play3D(void *self, u32 soundId, const Vec3f *pos, s32 *handle, s32 a, s32 b, s32 c, f32 volume, f32 pitch);
void AnmSet_SetRate(void *self, f32 rate);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, the default volume */

/* Runs one frame of the effect of a used card at position pos. It starts sounds, particle effects and the model
 * animation at the frames given in the parameter record. useFx sends the sounds through the sound effect (echo)
 * path; audible 0 stops them. */
void CRaceCardMotion_Update(CardMotion *self, Vec3f pos, s32 useFx, s32 audible) {
    void *soundManager;
    s32 i;
    s32 j;

    /* not drawn yet in this frame; the particle effects are switched on again below */
    self->unk78 = 0;
    self->effectActive[1] = 0;
    self->effectActive[0] = 0;
    if (self->param == NULL) {
        return;
    }
    /* the effect is over: only stop the sounds */
    if (self->frame > self->param->length) {
        self->frame++;
        if (self->soundsPlaying) {
            soundManager = gSoundManager;
            for (i = 0; i < 4; i++) {
                if (self->soundHandles[i] != 0) {
                    SoundManager_Stop(soundManager, &self->soundHandles[i], 5);
                    self->soundHandles[i] = 0;
                }
            }
        }
        return;
    }
    soundManager = gSoundManager;
    for (i = 0; i < 4; i++) {
        if (self->soundHandles[i] != 0) {
            /* ended by itself */
            if (!SoundManager_IsPlaying(soundManager, &self->soundHandles[i])) {
                self->soundHandles[i] = 0;
            }
            if (self->soundHandles[i] != 0) {
                /* sounds that are playing follow the position */
                if (audible) {
                    SoundManager_SetPosition(soundManager, &self->soundHandles[i], &pos);
                    if (useFx) {
                        SoundManager_SetFxSend(soundManager, &self->soundHandles[i], 1);
                    } else {
                        SoundManager_SetFxSend(soundManager, &self->soundHandles[i], 0);
                    }
                } else {
                    SoundManager_Stop(soundManager, &self->soundHandles[i], 5);
                    self->soundHandles[i] = 0;
                }
            }
        }
    }
    if (self->soundsEnabled) {
        /* the record has six sounds with ten start frames each, but there are only four handles: for 4 and 5 the test reads the fields behind the array */
        for (i = 0; i < 6; i++) {
            for (j = 0; j < 10; j++) {
                if (self->frame == self->param->soundFrames[i][j] && self->param->soundIds[i] >= 0
                    && self->soundHandles[i] == 0 && audible) {
                    SoundManager_Play3D(soundManager, self->param->soundIds[i], &pos, &self->soundHandles[i], 0, 0, 0,
                                        lbl_803B2FA8, 1.0f);
                    if (useFx) {
                        SoundManager_SetFxSend(soundManager, &self->soundHandles[i], 1);
                    } else {
                        SoundManager_SetFxSend(soundManager, &self->soundHandles[i], 0);
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        /* a particle effect is active from its first start frame on; negative frames are not used */
        self->effectActive[i] = 0;
        if (self->effects[i] != NULL) {
            for (j = 0; j < 10; j++) {
                if (self->param->effectFrames[i][j] >= 0 && self->frame >= self->param->effectFrames[i][j]) {
                    self->effectActive[i] = 1;
                }
            }
        }
    }
    /* let the model animation run */
    if (self->model != NULL && self->frame >= self->param->modelFrame) {
        AnmSet_SetRate(self->anims, 1.0f);
    }
    self->frame++;
}
#pragma use_lmw_stmw on
