/* game/story/race_racevoice__800A578C.c: RaceVoice_UpdatePlaying. Belongs to game/story/race_racevoice.c, kept apart because its declarations differ from its neighbours'. */
/* 800A578C size 0x314 tested: 3D position update, chains to the next queued id, clears finished slots | live: off: finished voices keep their handles; on: cleared; chained ids are started one after the other */
#include "wb/story.h"

#pragma use_lmw_stmw off
typedef struct VoiceVec3 {
    f32 x, y, z;
} VoiceVec3;

typedef struct VoiceRacer {
    u8 unk0[0x42C];
    VoiceVec3 pos; /* 0x42C */
    u8 unk438[0x128];
    u8 inTunnel; /* 0x560 */
} VoiceRacer;

extern const f32 lbl_803B2FA8;
extern void *gSoundManager;
extern s32 sRaceVoiceIds[16][61];
VoiceRacer *RaceManager_GetRacer(void *manager, s32 racer);
void SoundManager_Play(void *manager, s32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
void SoundManager_Play3D(void *manager, s32 soundId, VoiceVec3 *pos, void **handle, s32 front, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *manager, void **handle, s32 on);
s32 SoundManager_GetStatus(void *manager, void **handle);
s32 SoundManager_IsPlaying(void *manager, void **handle);
void SoundManager_SetPosition(void *manager, void **handle, VoiceVec3 *pos);
void RaceManager_SetCutinHudVisible(void *manager, s32 visible);

/* moves the 3D voices with the riders, starts chained lines and clears finished slots */
void RaceVoice_UpdatePlaying(RaceVoice *self) {
    void *sound = gSoundManager;
    s32 i;
    s32 isFront;

    for (i = 0; i < 8; i++) {
        if (self->handle[i] == NULL) {
            continue;
        }
        if (SoundManager_GetStatus(sound, &self->handle[i]) != 0) {
            if (self->playingFront[i] == 0) {
                VoiceRacer *racer = RaceManager_GetRacer(self->raceManager, i);
                if (racer != NULL) {
                    VoiceVec3 pos = racer->pos;
                    SoundManager_SetPosition(sound, &self->handle[i], &pos);
                }
            }
        } else if (self->nextId[i][0] != 0) {
            VoiceRacer *racer = RaceManager_GetRacer(self->raceManager, i);
            s32 speaker = self->frontSpeaker[i];
            if (racer != NULL) {
                VoiceVec3 pos = racer->pos;
                void *handle = NULL;
                if ((self->nextFront[i][0] != 0 || speaker) && self->unk1E6[0] == 0) {
                    if (self->naviHandle == NULL) {
                        SoundManager_Play(gSoundManager, self->nextId[i][0], &handle, speaker, 0, lbl_803B2FA8, 1.0f);
                        isFront = 1;
                    }
                } else {
                    SoundManager_Play3D(sound, self->nextId[i][0], &pos, &handle, self->nextFront[i][0], speaker, 0, lbl_803B2FA8, 1.0f);
                }
                if (handle != NULL) {
                    self->handle[i] = handle;
                    self->playingFront[i] = isFront;
                    if (self->nextFront[i][0] != 0 && isFront) {
                        self->frontHandle = handle;
                    }
                    if (racer->inTunnel != 0 && !isFront) {
                        SoundManager_SetFxSend(sound, &self->handle[i], 1);
                    } else {
                        SoundManager_SetFxSend(sound, &self->handle[i], 0);
                    }
                }
            }
            self->nextId[i][0] = self->nextId[i][1];
            self->nextFront[i][0] = self->nextFront[i][1];
            self->nextId[i][1] = self->nextId[i][2];
            self->nextFront[i][1] = self->nextFront[i][2];
            self->nextId[i][2] = self->nextId[i][3];
            self->nextFront[i][2] = self->nextFront[i][3];
            self->nextId[i][3] = 0;
        } else {
            if (self->frontHandle == self->handle[i]) {
                self->frontHandle = NULL;
            }
            self->handle[i] = NULL;
            self->playTicket[i] = 0;
        }
    }
    if (self->naviHandle != NULL && !SoundManager_IsPlaying(sound, &self->naviHandle)) {
        s32 soundId = self->naviIds[1];
        if (soundId != 0) {
            if (self->unk1E4 == 0) {
                soundId += 102;
            }
            SoundManager_Play(sound, soundId, &self->naviHandle, 0, 0, lbl_803B2FA8, 1.0f);
            self->naviIds[0] = self->naviIds[1];
            self->naviIds[1] = self->naviIds[2];
            self->naviIds[2] = self->naviIds[3];
            self->naviIds[3] = self->naviIds[4];
            self->naviIds[4] = 0;
        } else {
            self->naviHandle = NULL;
            RaceManager_SetCutinHudVisible(self->raceManager, 0);
        }
    }
    if (self->prepared == 0 && self->preparedHandle != NULL && !SoundManager_IsPlaying(sound, &self->preparedHandle)) {
        self->preparedHandle = NULL;
    }
}
