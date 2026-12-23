/* game/story/race_racevoice__800A543C.c: RaceVoice_PlayKind20. Belongs to game/story/race_racevoice.c, kept apart because its declarations differ from its neighbours'. */
/* 800A543C size 0x194 tested: live test: Code: RaceVoice_Update calls it for kinds 20 and 21, and decimal kind 14 never comes here. For one family in decimal, 800A52A8 PlayKind13 (kind 19) should become PlayKind19 and 800A55D0 Pla */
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

/* request kinds 0x14 and 0x15 */
void RaceVoice_PlayKind20(RaceVoice *self, s32 rider, s32 ticket, s32 kind, s32 front) {
    void *handle;
    VoiceVec3 pos;
    s32 chara = self->riderChara[rider];
    s32 speaker = self->frontSpeaker[rider];
    VoiceRacer *racer;
    s32 column;
    s32 soundId;
    s32 isFront;

    if (chara < 0 || chara >= 16) {
        return;
    }
    racer = RaceManager_GetRacer(self->raceManager, rider);
    pos = racer->pos;
    column = 9;
    if (kind == 0x15) {
        column = rand() % 3 + 9;
    }
    soundId = sRaceVoiceIds[chara][column];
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
        self->nextId[rider][0] = 0;
    }
}
