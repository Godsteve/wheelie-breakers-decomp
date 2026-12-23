/* game/engine/race_racer_duel__8003C454.c: RacerDuel_ApplyMagicToTargets. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003C454 size 0xE4 proven: CollectTargets, then ApplyMagic on each */
#include "wb/engine.h"

typedef struct CardRecord { u16 number; u16 kind; u16 index; } CardRecord;
typedef struct MagicRecord { s16 unk0; s16 unk2; s16 unk4; s16 targetMode; } MagicRecord;
typedef struct DuelCounterView { u8 unk0[0x256]; s16 activeCard; s16 counterGain; } DuelCounterView;
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
MagicRecord *CardInfo_GetMagic(void *cardInfo, u16 index);
void Racer_CollectTargets(Racer *racer, s16 *targets, s32 mode);
Racer *RaceManager_GetRacer(RaceManager *manager, s32 index);
void Racer_ApplyMagic(Racer *target, Racer *source, s16 card);

/* Lets a magic card work on all its targets. Returns 1 when a human was among them, but always 0 for target
 * modes 0 and 1. */
s32 RacerDuel_ApplyMagicToTargets(RacerDuel *self, s16 card) {
    s16 targets[8];
    s32 hitHuman = 0;
    CardRecord *record = CardInfo_GetCard(gCardInfo, card);
    MagicRecord *magic;
    s32 i;
    s32 mode;

    if (record != NULL) {
        magic = CardInfo_GetMagic(gCardInfo, record->index);
        ((DuelCounterView *)self)->activeCard = card;
        ((DuelCounterView *)self)->counterGain = 0;
        /* The target mode of the card decides who is hit; unused places are -1. */
        Racer_CollectTargets(self->racer, targets, magic->targetMode);
        for (i = 0; i < 8; i++) {
            if (targets[i] >= 0) {
                Racer *target = RaceManager_GetRacer(self->raceManager, targets[i]);

                Racer_ApplyMagic(target, self->racer, card);
                if (target->isHuman) {
                    hitHuman = 1;
                }
            }
        }
        if ((u16)(s32)magic->targetMode <= 1) {
            hitHuman = 0;
        }
        /* No card is working any more. */
        ((DuelCounterView *)self)->activeCard = -2;
        ((DuelCounterView *)self)->counterGain = 0;
    }
    return hitHuman;
}
