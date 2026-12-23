/* game/story/race_racevoice_part2.c  0x800A3D38-0x800A43D4. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 RaceVoice_IsFrontVoicePlaying(RaceVoice *self);
s32 RaceVoice_IsNaviPlaying(RaceVoice *self);
s32 RaceVoice_IsPreparedLineReady(RaceVoice *self);
s32 RaceVoice_IsTicketActive(RaceVoice *self, u32 ticket);
void RaceVoice_PrepareLine(RaceVoice *self, s32 soundId);
s32 RaceVoice_Request(RaceVoice *self, s16 rider, s16 kind, u8 front);
void RaceVoice_RequestNavi(RaceVoice *self, s32 kind, s32 naviNo, s32 variant);
void RaceVoice_StartPreparedLine(RaceVoice *self);
s32 SoundManager_GetStatus(void *manager, void **handle);
void SoundManager_Prepare(void *manager, s32 soundId, void **handle, s32 loop, s32 playParam);
void SoundManager_StartPrepared(void *arg0, u32 *arg1, f32 farg0, f32 farg1);
void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);
extern void *gSoundManager;
extern f32 lbl_803B3878;

/* 800A3D38 size 0xF0 tested: queues kind for a rider if free, returns the ticket number | live: off for 12 s of racing: no rider voice at all; on: many */
/* Asks for a voice line of a rider. Returns a ticket number that can be checked later, or 0 when the request
 * was refused. front makes the line more important. */
s32 RaceVoice_Request(RaceVoice *self, s16 rider, s16 kind, u8 front) {
    s32 interrupt;

    if (self->disabled != 0 || self->blockRequests != 0) {
        return 0;
    }
    interrupt = 0;
    if (front != 0) {
        /* Only these kinds are accepted while a line of the rider is playing, and only if front is set. RaceVoice_Update starts them when that line is over. */
        switch (kind) {
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 19:
            interrupt = 1;
            /* Not when a request of the same kind is already waiting. */
            if (self->handle[rider] != NULL && kind == self->request[rider]) {
                interrupt = 0;
            }
            break;
        }
    }
    /* Otherwise the rider has to be silent. */
    if (!interrupt) {
        if (self->handle[rider] != NULL) {
            return 0;
        }
        if (self->nextId[rider][0] != 0) {
            return 0;
        }
    }
    self->request[rider] = kind;
    self->requestFront[rider] = front;
    self->requestTicket[rider] = self->nextTicket++;
    return self->requestTicket[rider];
}

/* 800A3E28 size 0x60 tested: 80061598 with sound id +1B8 and handle +1D0, sets flag +1D4; callers pass 62h | live: race restart: off: no prepared sound (handle 0); on: STR_VOICE_MC_069_1 prepared */
/* Prepares one announcer line in advance, so that it can start without a delay. */
void RaceVoice_PrepareLine(RaceVoice *self, s32 soundId) {
    if (self->prepared == 0) {
        SoundManager_Prepare(gSoundManager, soundId, &self->preparedHandle, 0, 0);
        self->naviIds[0] = soundId;
        self->prepared = 1;
    }
}

/* 800A3E88 size 0x50 tested: 80061794 on handle +1D0 with volume 1, pitch 1, clears +1D4 | live: race restart: off: prepared flag stays 1 and the line never plays; on: flag 0 at 1.9 s */
void RaceVoice_StartPreparedLine(RaceVoice *self) {
    if ((s32) self->prepared != 0) {
        SoundManager_StartPrepared(gSoundManager, (u32 *) &self->preparedHandle, 1.0f, lbl_803B3878);
        self->prepared = 0;
    }
}

/* 800A3ED8 size 0x84 tested: true when no line is prepared or sound status is 2; retries on 0 or 4 | live: race restart: off(0): screen stays black, countdown never starts */
/* Returns 1 when the prepared line can be played, or when none was asked for. If preparing has failed or
 * stopped, it is started again. */
s32 RaceVoice_IsPreparedLineReady(RaceVoice *self) {
    s32 status;

    if (self->prepared != 0) {
        status = SoundManager_GetStatus(gSoundManager, &self->preparedHandle);
        /* 2 = ready; 0 = no sound there, prepare it again. 4 is tested too, but SoundManager_GetStatus never returns it. */
        if (status == 2) {
            return 1;
        }
        if (status == 0 || status == 4) {
            SoundManager_Prepare(gSoundManager, self->naviIds[0], &self->preparedHandle, 0, 0);
        }
        return 0;
    }
    return 1;
}

/* 800A3F5C size 0x13C tested: queues an announcer line (kind +1D6, args +1DA, +1DC); kinds 4,5,6,E,F have priority | live: race start: off: announcer picture and line do not come */
/* Asks for an announcer line. Less important lines are dropped while the announcer is speaking; important ones
 * interrupt him. */
void RaceVoice_RequestNavi(RaceVoice *self, s32 kind, s32 naviNo, s32 variant) {
    s32 isImportant;
    s32 isResult;

    isImportant = 0;
    /* Important kinds. */
    if (kind == 4 || kind == 6 || kind == 0xF || kind == 0xE || kind == 5) {
        isImportant = 1;
    }
    isResult = 0;
    /* Kind 7 is never dropped, but does not interrupt either. */
    if (kind == 7) {
        isResult = 1;
    }
    if ((self->naviHandle != NULL || self->naviRequest != 0) && !isImportant && !isResult) {
        return;
    }
    /* These three important lines cannot be interrupted. */
    if (isImportant && self->naviHandle != NULL && (self->naviPlaying == 4 || self->naviPlaying == 5 || self->naviPlaying == 6)) {
        return;
    }
    if (self->unk1E6[1] != 0 && !isImportant && !isResult) {
        return;
    }
    if (isImportant && self->naviHandle != NULL && self->naviPlaying != 7) {
        /* Cut the current line off within 5 frames. */
        SoundManager_Stop(gSoundManager, &self->naviHandle, 5);
        self->naviHandle = NULL;
    }
    self->naviRequest = kind;
    self->naviArg0 = naviNo;
    self->naviArg1 = variant;
    self->naviArg2 = 0;
}

/* 800A4098 size 0x14 proven: handle +1CC not 0 */
s32 RaceVoice_IsNaviPlaying(RaceVoice *self) {
    return self->naviHandle != NULL;
}

/* 800A40AC size 0x28 tested: handle +1CC or +1F0 not 0 | live: race restart: returning 1: screen stays black, the start waits for the voice */
s32 RaceVoice_IsFrontVoicePlaying(RaceVoice *self) {
    if (((void *) self->naviHandle != NULL) || ((void *) self->frontHandle != NULL)) {
        return 1;
    }
    return 0;
}

/* 800A40D4 size 0x14C proven: compares the ticket with all 8 playing and queued tickets */
/* Returns 1 while the line of a ticket is waiting or being played. */
s32 RaceVoice_IsTicketActive(RaceVoice *self, u32 ticket) {
    s32 active = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (ticket == self->playTicket[i]) {
            active = 1;
            break;
        }
        if (ticket == self->requestTicket[i]) {
            active = 1;
            break;
        }
    }
    return active;
}

/* 800A4220 size 0x1B4 tested: sound id from 80254B60 by kind column 80269DC8 | live: request kinds 1,2,3,7,12,13,16,17,18 written in memory: one line of that rider plays; off: silent */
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
void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);
extern s32 sRaceVoiceKindColumn[];

/* kinds with a fixed line: stops the running line of the rider and plays the new one */
void RaceVoice_PlaySimple(RaceVoice *self, s32 rider, s32 kind, s32 ticket, s32 front) {
    void *handle;
    VoiceVec3 pos;
    s32 chara = self->riderChara[rider];
    s32 soundId = sRaceVoiceIds[chara][sRaceVoiceKindColumn[kind]];
    s32 speaker = self->frontSpeaker[rider];
    VoiceRacer *racer = RaceManager_GetRacer(self->raceManager, rider);
    s32 isFront;

    pos = racer->pos;
    if (self->handle[rider] != NULL) {
        SoundManager_Stop(gSoundManager, &self->handle[rider], 0);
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
