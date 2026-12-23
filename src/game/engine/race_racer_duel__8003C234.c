/* game/engine/race_racer_duel__8003C234.c: RacerDuel_ActivateMagic. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003C234 size 0x220 proven: cost, targets, effects */
#include "wb/engine.h"

typedef struct CardRecord { u16 number; u16 kind; u16 index; } CardRecord;
typedef struct MagicRecord { s16 unk0; s16 delivery; } MagicRecord;
extern void *gCardInfo;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8;
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
MagicRecord *CardInfo_GetMagic(void *cardInfo, u16 index);
void RacerDuel_RemoveHandCard(RacerDuel *self, s32 slot, s32 reason);
s32 RacerDuel_ApplyMagicToTargets(RacerDuel *self, s16 card);
void RacerDuel_ShootMagicProjectile(RacerDuel *self, s32 card);
s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);
void SoundManager_Play3D(void *manager, s32 soundId, Vec3f *pos, s32 *handle, s32 paramA, s32 paramB, s32 paramC, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *manager, s32 *handle, s32 enable);
void RaceManager_SetHudStatusFlag14C(RaceManager *manager, s16 racerIndex, s32 flag);
void RaceManager_SetHudCardNo(RaceManager *manager, s16 racerIndex, s32 value);

/* Plays the pending magic card: its targets are hit at once, or a projectile is dropped on the course. */
void RacerDuel_ActivateMagic(RacerDuel *self) {
    CardRecord *record;
    MagicRecord *magic;
    Vec3f pos;
    s32 handle;
    s32 card;
    s32 hitHuman;

    if (self->pendingCard < 0) {
        return;
    }
    record = CardInfo_GetCard(gCardInfo, self->pendingCard);
    if (record != NULL && record->kind == 1) {
        magic = CardInfo_GetMagic(gCardInfo, record->index);
        card = self->pendingCard;
        RacerDuel_RemoveHandCard(self, self->pendingHandSlot, 0);
        /* Counter of used spells for the points after the race (+0x434). */
        (*(s32 *)&self->unk430[4])++;
        hitHuman = 0;
        /* 0 = works at once, 1 = projectile. */
        switch (magic->delivery) {
        case 0:
            hitHuman = RacerDuel_ApplyMagicToTargets(self, self->pendingCard);
            break;
        case 1:
            RacerDuel_ShootMagicProjectile(self, self->pendingCard);
            break;
        }
        /* With several humans the hit does not count for the choice of the voice line. */
        if (self->raceManager->humanCount >= 2) {
            hitHuman = 0;
        }
        {
            s16 usedCard = self->pendingCard;

            if (self->usedCount >= 0 && self->usedCount < 25) {
                self->usedCards[self->usedCount++] = usedCard;
            }
        }
        self->pendingCard = -1;
        /* unkFC = a replay is running. The line is left out when a human was hit, because that racer speaks. */
        if (self->raceManager->unkFC || !hitHuman) {
            if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                RaceVoice_Request(self->telop, self->racerIndex, 8, 0);
            }
        }
        pos = self->racer->pos;
        if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
            /* Sound of a magic card; in a tunnel it gets reverb. */
            SoundManager_Play3D(gSoundManager, 0x4BE, &pos, &handle, 0, 0, 0, lbl_803B2FA8, 1.0f);
            if (self->racer->inTunnel) {
                SoundManager_SetFxSend(gSoundManager, &handle, 1);
            }
        }
        /* 0x19 = 25: icon for a used magic card. */
        RaceManager_SetHudStatusFlag14C(self->raceManager, self->racerIndex, 0x19);
        RaceManager_SetHudStatusFlag14C(self->raceManager, self->racerIndex, 0x12);
        RaceManager_SetHudCardNo(self->raceManager, self->racerIndex, card);
    }
}
