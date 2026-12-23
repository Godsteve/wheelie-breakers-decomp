/* game/engine/race_racer_duel__8003C538.c: RacerDuel_ShootMagicProjectile. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003C538 size 0x110 proven: fills a projectile */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
struct CardRecord { u16 number; u16 kind; u16 index; };
struct MagicRecord { u8 unk0[0x1E]; s16 shotId; };
struct ShotRecord { u8 unk0[0x40]; s16 power; };
struct ShotDamage {
    s16 attack; /* 0x0 */
    s16 unk2;   /* 0x2 */
    s16 card;   /* 0x4 */
    s16 power;  /* 0x6 */
    u32 serial; /* 0x8, not set here: only monster attacks have one */
};
extern void *gCardInfo;
void *RaceManager_FindFreeShot(RaceManager *manager);
void Shot_SetOwner(void *shot, Racer *owner);
VEC3 Racer_GetRearPos(Racer *racer);
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
MagicRecord *CardInfo_GetMagic(void *cardInfo, u16 index);
ShotRecord *CardInfo_GetShot(void *cardInfo, s32 index);
void Shot_SetPosVel(void *shot, VEC3 pos, VEC3 velocity);
void Shot_SetDamageInfo(void *shot, ShotDamage *damage);
void Shot_Create(void *shot, s16 shotId);

/* Drops a magic card as a projectile behind the bike. It does not move. The shot data of the card give
 * the number of the effect a hit has. */
void RacerDuel_ShootMagicProjectile(RacerDuel *self, s32 cardNo) {
    void *shot = RaceManager_FindFreeShot(self->raceManager);
    Shot_SetOwner(shot, self->racer);
    VEC3 pos = Racer_GetRearPos(self->racer);
    VEC3 vel(0.0f, 0.0f, 0.0f);
    ShotDamage damage;
    /* Fill in what happens to a racer who touches it. */
    damage.attack = 0;
    damage.unk2 = 0;
    damage.card = cardNo;
    CardRecord *card = CardInfo_GetCard(gCardInfo, self->pendingCard);
    if (card != NULL) {
        MagicRecord *magic = CardInfo_GetMagic(gCardInfo, card->index);
        damage.power = CardInfo_GetShot(gCardInfo, magic->shotId)->power;
        Shot_SetPosVel(shot, pos, vel);
        Shot_SetDamageInfo(shot, &damage);
        Shot_Create(shot, magic->shotId);
    }
}
}
#pragma cplusplus reset
