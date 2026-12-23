/* game/story/race_racevoice__800A43D4.c: RaceVoice_PlayKind4. Belongs to game/story/race_racevoice.c, kept apart because its declarations differ from its neighbours'. */
/* 800A43D4 size 0x3E0 tested: kind 4 (from 8003BDE0); finds the rider's current monster (player +244) in 80269E20 for a monster-specific id | live: request kind 4 written in memory: only this handler runs and a line of that rider  */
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
extern const s32 sRaceVoiceIds[16][61];
VoiceRacer *RaceManager_GetRacer(void *manager, s32 racer);
void SoundManager_Play(void *manager, s32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
void SoundManager_Play3D(void *manager, s32 soundId, VoiceVec3 *pos, void **handle, s32 front, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *manager, void **handle, s32 on);
void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);
s32 rand(void);
s16 Racer_GetFieldMonster(VoiceRacer *racer);
extern s16 sRaceVoiceMonsters[16][5];
extern u8 *gGameData;

/* request kind 4: a line made for the rider's field monster or one of three general lines */
void RaceVoice_PlayKind4(RaceVoice *self, s32 rider, s32 ticket, s32 front) {
    VoiceVec3 pos;
    void *specialHandle;
    void *handle;
    s32 chara = self->riderChara[rider];
    s32 speaker = self->frontSpeaker[rider];
    VoiceRacer *racer = RaceManager_GetRacer(self->raceManager, rider);
    s16 monster;
    s32 index;
    s32 i;
    s32 general;
    s32 column;
    s32 soundId;
    s32 isFront;

    pos = racer->pos;
    monster = Racer_GetFieldMonster(racer);
    index = -1;
    for (i = 0; i < 5; i++) {
        if (monster == sRaceVoiceMonsters[chara][i]) {
            index = i;
            break;
        }
    }
    if (chara == 4 && gGameData[0x7D4C] != 0 && monster == 14 && rand() % 4 == 0) {
        self->nextId[rider][0] = sRaceVoiceIds[chara][23];
        self->nextId[rider][1] = 0;
        self->nextFront[rider][0] = front;
        soundId = sRaceVoiceIds[chara][48];
        specialHandle = NULL;
        isFront = 0;
        if ((front || speaker) && self->unk1E6[0] == 0) {
            if (self->naviHandle == NULL) {
                SoundManager_Play(gSoundManager, soundId, &specialHandle, speaker, 0, lbl_803B2FA8, 1.0f);
                isFront = 1;
            }
        } else {
            SoundManager_Play3D(gSoundManager, soundId, &pos, &specialHandle, front, speaker, 0, lbl_803B2FA8, 1.0f);
        }
        if (specialHandle != NULL) {
            self->handle[rider] = specialHandle;
            self->playingFront[rider] = isFront;
            self->playTicket[rider] = ticket;
            if (front && isFront) {
                self->frontHandle = specialHandle;
            }
            if (racer->inTunnel != 0 && !isFront) {
                SoundManager_SetFxSend(gSoundManager, &self->handle[rider], 1);
            } else {
                SoundManager_SetFxSend(gSoundManager, &self->handle[rider], 0);
            }
        }
        return;
    }
    general = 1;
    if (index >= 0 && rand() % 4 != 0) {
        general = 0;
    }
    if (general) {
        column = rand() % 3 + 15;
    } else {
        column = index + 23;
    }
    if (self->handle[rider] != NULL) {
        SoundManager_Stop(gSoundManager, &self->handle[rider], 0);
    }
    soundId = sRaceVoiceIds[chara][column];
    if (soundId == 0) {
        soundId = sRaceVoiceIds[chara][15];
    }
    handle = NULL;
    isFront = 0;
    if ((front || speaker) && self->unk1E6[0] == 0) {
        if (self->naviHandle == NULL) {
            SoundManager_Play(gSoundManager, soundId, &handle, speaker, 0, lbl_803B2FA8, 1.0f);
            isFront = 1;
        }
    } else {
        SoundManager_Play3D(gSoundManager, soundId, &pos, &handle, front, speaker, 0, lbl_803B2FA8, 1.0f);
    }
    if (handle != NULL) {
        self->handle[rider] = handle;
        self->playingFront[rider] = isFront;
        self->playTicket[rider] = ticket;
        if (front && isFront) {
            self->frontHandle = handle;
        }
        if (racer->inTunnel != 0 && !isFront) {
            SoundManager_SetFxSend(gSoundManager, &self->handle[rider], 1);
        } else {
            SoundManager_SetFxSend(gSoundManager, &self->handle[rider], 0);
        }
    }
}
