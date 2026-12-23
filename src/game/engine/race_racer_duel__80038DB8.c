/* game/engine/race_racer_duel__80038DB8.c: RacerDuel_AreTargetsReady. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 80038DB8 size 0xF8 tested: live test: Code: the loop sets the result to 0 and stops at the first target that is not ready. It returns 1 only if all are ready or the card needs no target. | was RacerDuel_HasReadyTarget */
#include "wb/engine.h"

typedef struct CardRecord { u16 number; u16 kind; u16 index; } CardRecord;
typedef struct MagicRecord { s16 unk0; s16 unk2; s16 unk4; s16 needsTarget; } MagicRecord;
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
MagicRecord *CardInfo_GetMagic(void *cardInfo, u16 index);
void Racer_CollectTargets(Racer *racer, s16 *targets, s32 mode);
Racer *RaceManager_GetRacer(RaceManager *manager, s32 index);
RacerDuel *Racer_GetDuel(Racer *racer);

/* Returns 1 when all targets of a magic card can be hit again. With humansOnly set, only human targets are
 * tested. Cards of other kinds and cards without a target are always ready. */
s32 RacerDuel_AreTargetsReady(RacerDuel *self, s16 card, s32 humansOnly) {
    s16 targets[8];
    MagicRecord *magic;
    CardRecord *record = CardInfo_GetCard(gCardInfo, card);
    s32 result;
    s32 needsTarget;
    s32 i;

    if (record->kind != 1) {
        return 1;
    }
    magic = CardInfo_GetMagic(gCardInfo, record->index);
    needsTarget = magic->needsTarget;
    if (needsTarget == 0) {
        return 1;
    }
    Racer_CollectTargets(self->racer, targets, needsTarget);
    result = 1;
    for (i = 0; i < 8; i++) {
        if (targets[i] >= 0) {
            Racer *racer = RaceManager_GetRacer(self->raceManager, targets[i]);

            if (!humansOnly || racer->isHuman) {
                RacerDuel *duel = Racer_GetDuel(racer);
                s32 ready;

                /* Ready when the racer has never been a target, or not in the last 300 frames. */
                if (duel->timer278 < 0 || duel->timer278 >= 300) {
                    ready = 1;
                } else {
                    ready = 0;
                }
                if (!ready) {
                    result = 0;
                    break;
                }
            }
        } else {
            break;
        }
    }
    return result;
}
