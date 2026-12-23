/* game/story/race_racevoice__800A47B4.c: RaceVoice_PlayKind5. Belongs to game/story/race_racevoice.c, kept apart because its declarations differ from its neighbours'. */
/* 800A47B4 size 0x578 tested: kind 5 (from 8003BDE0); monster-specific ids, chains several through +98 | live: request kind 5 written in memory: only this handler runs and a line of that rider plays; off: silent */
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
extern s16 sRaceVoiceMonsters[16][5];

/* request kind 5: rider 1 with monster 0 or 1 and rider 2 with monster 5 speak a chain of three lines one time
   in four; otherwise the general line is followed by the line of the field monster, if there is one */
void RaceVoice_PlayKind5(RaceVoice *self, s32 rider, s32 ticket, s32 front) {
    VoiceVec3 pos;
    void *introHandle;
    void *specialHandle;
    void *handle;
    s32 chara = self->riderChara[rider];
    s32 speaker = self->frontSpeaker[rider];
    VoiceRacer *racer = RaceManager_GetRacer(self->raceManager, rider);
    s16 monster;
    s32 isFront;
    s32 index;
    s32 i;
    s32 column;
    s32 soundId;

    pos = racer->pos;
    monster = Racer_GetFieldMonster(racer);
    isFront = 0;
    if (chara == 1) {
        if ((monster == 0 || monster == 1) && rand() % 4 == 0) {
            if (monster == 0) {
                self->nextId[rider][0] = sRaceVoiceIds[chara][19];
                self->nextId[rider][1] = sRaceVoiceIds[chara][23];
                self->nextId[rider][2] = 0;
                self->nextFront[rider][0] = front;
                self->nextFront[rider][1] = front;
                column = 22;
            } else {
                self->nextId[rider][0] = sRaceVoiceIds[chara][19];
                self->nextId[rider][1] = sRaceVoiceIds[chara][24];
                self->nextId[rider][2] = 0;
                self->nextFront[rider][0] = front;
                self->nextFront[rider][1] = front;
                column = 21;
            }
            soundId = sRaceVoiceIds[chara][column];
            introHandle = NULL;
            if ((front || speaker) && self->unk1E6[0] == 0) {
                if (self->naviHandle == NULL) {
                    SoundManager_Play(gSoundManager, soundId, &introHandle, speaker, 0, lbl_803B2FA8, 1.0f);
                    isFront = 1;
                }
            } else {
                SoundManager_Play3D(gSoundManager, soundId, &pos, &introHandle, front, speaker, 0, lbl_803B2FA8, 1.0f);
            }
            if (introHandle != NULL) {
                self->handle[rider] = introHandle;
                self->playingFront[rider] = isFront;
                self->playTicket[rider] = ticket;
                if (front && isFront) {
                    self->frontHandle = introHandle;
                }
                if (racer->inTunnel != 0 && !isFront) {
                    SoundManager_SetFxSend(gSoundManager, &self->handle[rider], 1);
                } else {
                    SoundManager_SetFxSend(gSoundManager, &self->handle[rider], 0);
                }
            }
            return;
        }
    } else if (chara == 2 && monster == 5 && rand() % 4 == 0) {
        self->nextId[rider][0] = sRaceVoiceIds[chara][19];
        self->nextId[rider][1] = sRaceVoiceIds[chara][23];
        self->nextId[rider][2] = 0;
        self->nextFront[rider][0] = front;
        self->nextFront[rider][1] = front;
        soundId = sRaceVoiceIds[chara][48];
        specialHandle = NULL;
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
    index = -1;
    for (i = 0; i < 5; i++) {
        if (monster == sRaceVoiceMonsters[chara][i]) {
            index = i;
            break;
        }
    }
    column = index + 23;
    if (index < 0) {
        self->nextId[rider][0] = 0;
    } else {
        self->nextId[rider][0] = sRaceVoiceIds[self->riderChara[rider]][column];
        self->nextId[rider][1] = 0;
        self->nextFront[rider][0] = front;
    }
    soundId = sRaceVoiceIds[chara][19];
    if (soundId == 0) {
        soundId = sRaceVoiceIds[chara][19];
    }
    handle = NULL;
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
    } else {
        self->nextId[rider][0] = 0;
    }
}
