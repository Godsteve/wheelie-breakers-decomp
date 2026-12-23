/* game/story/race_racevoice__800A4D2C.c: RaceVoice_PlayKind6. Belongs to game/story/race_racevoice.c, kept apart because its declarations differ from its neighbours'. */
/* 800A4D2C size 0x268 tested: kind 6 (from 8003C050); finds the current monster in 80269EC0, columns 1Ch+ | live: request kind 6 written in memory: only this handler runs and a line of that rider plays; off: silent */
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
s32 rand(void);
s16 Racer_GetFieldMonster(VoiceRacer *racer);
extern s16 sRaceVoiceMonstersKind6[16][5];
extern u8 *gGameData;

/* request kind 6: a line made for the rider's field monster if there is one */
void RaceVoice_PlayKind6(RaceVoice *self, s32 rider, s32 ticket, s32 front) {
    void *handle;
    VoiceVec3 pos;
    s32 chara = self->riderChara[rider];
    s32 speaker = self->frontSpeaker[rider];
    VoiceRacer *racer = RaceManager_GetRacer(self->raceManager, rider);
    s16 monster;
    s32 index;
    s32 i;
    s32 column;
    s32 soundId;
    s32 isFront;

    pos = racer->pos;
    monster = Racer_GetFieldMonster(racer);
    index = -1;
    for (i = 0; i < 5; i++) {
        if (monster == sRaceVoiceMonstersKind6[chara][i]) {
            index = i;
            break;
        }
    }
    if (index >= 0) {
        column = index + 28;
        if (gGameData[0x7D4C] != 0 && monster == 5 && rand() % 100 < 20) {
            column = 55;
        }
    } else {
        column = 31;
    }
    soundId = sRaceVoiceIds[chara][column];
    if (soundId == 0) {
        soundId = sRaceVoiceIds[chara][28];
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
        self->nextId[rider][0] = 0;
    }
}
