/* game/race2/race_racer_effect__8009DF54.c: RacerEffect_Update. Belongs to game/race2/race_racer_effect.c, kept apart because its declarations differ from its neighbours'. */
/* 8009DF54 size 0x1FC proven: frame count, SE at record+6, effect start frames record+10/12 */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3e.h"
extern "C" {
struct RacerEffectRecord {
    u8 unk0[2];
    s16 lastFrame; /* 0x2 */
    s16 seId; /* 0x4 */
    s16 seFrame; /* 0x6 */
    s16 effectId[2]; /* 0x8 -1 none */
    u8 unkC[4];
    s16 effectStart[2]; /* 0x10 */
    VEC3 effectOffset[2]; /* 0x14 */
    f32 effectScale[2]; /* 0x2C in tenths */
};
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */
void SoundManager_Play3D(void *self, s32 soundId, VEC3 *pos, s32 *handle, s32 front, s32 speaker, s32 player, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *self, s32 *handle, s32 on);
void SoundManager_Stop(void *self, s32 *handle, s32 fadeFrames);
s32 SoundManager_IsPlaying(void *self, s32 *handle);
void SoundManager_SetPosition(void *self, s32 *handle, VEC3 *pos);

/* One frame of the effect: keeps the sound at the racer, starts it and switches the two particle effects on. */
void RacerEffect_Update(RacerEffect *self, VEC3 pos, s32 isInTunnel, s32 soundOn) {
#define RECORD ((RacerEffectRecord *)self->record)
    self->effectOn[0] = self->effectOn[1] = 0;
    if (RECORD != NULL && self->frame <= RECORD->lastFrame) {
        void *sound = gSoundManager;
        if (self->seHandle != 0) {
            if (!SoundManager_IsPlaying(sound, &self->seHandle)) {
                self->seHandle = 0;
            }
            if (self->seHandle != 0) {
                if (soundOn) {
                    SoundManager_SetPosition(sound, &self->seHandle, &pos);
                    if (isInTunnel) {
                        SoundManager_SetFxSend(sound, &self->seHandle, 1);
                    } else {
                        SoundManager_SetFxSend(sound, &self->seHandle, 0);
                    }
                } else {
                    SoundManager_Stop(sound, &self->seHandle, 5);
                    self->seHandle = 0;
                }
            }
        }
        if (self->playSe && self->frame == RECORD->seFrame && RECORD->seId >= 0 && self->seHandle == 0) {
            if (self->seHandle != 0) {
                SoundManager_Stop(sound, &self->seHandle, 30);
                self->seHandle = 0;
            }
            s32 seId = RECORD->seId;
            if (soundOn) {
                SoundManager_Play3D(sound, seId, &pos, &self->seHandle, 0, 0, 0, lbl_803B2FA8, 1.0f);
                if (isInTunnel) {
                    SoundManager_SetFxSend(sound, &self->seHandle, 1);
                }
            }
        }
        for (s32 i = 0; i < 2; i++) {
            self->effectOn[i] = 0;
            if (self->effect[i] != NULL && self->frame >= RECORD->effectStart[i]) {
                self->effectOn[i] = 1;
            }
        }
        self->frame++;
    }
#undef RECORD
}
}
#pragma cplusplus reset
