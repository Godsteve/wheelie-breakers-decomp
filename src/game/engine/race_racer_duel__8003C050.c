/* game/engine/race_racer_duel__8003C050.c: RacerDuel_MonsterAttackCommand. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003C050 size 0x1E4 proven: checks cost and starts the attack */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
f32 Vec3_Length(VEC3 v);
s32 RaceMonster_StartAttack(void *self);
s32 RaceMonster_GetCardAttackCost(void *self);
s32 RaceVoice_Request(void *self, s16 rider, s16 kind, u8 front);
Racer *RaceManager_GetRacer(RaceManager *self, s32 racerNo);

static inline VEC3 Racer_GetPos(Racer *racer) {
    return *(VEC3 *)&racer->pos;
}

/* the player asked for a monster attack */
void RacerDuel_MonsterAttackCommand(RacerDuel *self) {
    if (self->attackRequest) {
        self->attackRequest = 0;
        if (RaceMonster_StartAttack(self->monster)) {
            if (!(self->flags & 0x80000)) {
                s16 cost = RaceMonster_GetCardAttackCost(self->monster) - self->costModifierB;
                if (cost < 0) {
                    cost = 0;
                }
                self->dCounter -= cost;
            }
            if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                VEC3 pos = Racer_GetPos(self->racer);
                s32 count = self->raceManager->racerCount;
                s32 isNear = 0;
                for (s32 i = 0; i < count; i++) {
                    if (self->racerIndex != i) {
                        VEC3 diff = Racer_GetPos(RaceManager_GetRacer(self->raceManager, i)) - pos;
                        diff.y = 0.0f;
                        if (Vec3_Length(diff) < 20.0f) {
                            isNear = 1;
                            break;
                        }
                    }
                }
                if (!isNear && self->raceManager->soundEnabled && self->racer->soundEnabled) {
                    RaceVoice_Request(self->telop, self->racerIndex, 6, 0);
                }
            }
            self->racer->eventBits |= 0x20;
        }
    }
}
}
#pragma cplusplus reset
