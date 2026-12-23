/* game/race2/card_monster_info__800993FC.c: MonsterInfo_FindRacerEffect. Belongs to game/race2/card_monster_info.c, kept apart because its declarations differ from its neighbours'. */
/* 800993FC size 0x4C likely: finds 0x104 record by id; used by racer card code and RacerEffect | live: ran only where expected */
#include "wb/race2.h"

typedef struct MonsterInfoHeader {
    u8 unk0[6];
    s16 actionCount; /* 0x6 */
    s16 racerEffectCount; /* 0x8 */
} MonsterInfoHeader;
typedef struct RacerEffectEntry {
    s16 id; /* 0x0 */
    u8 unk2[0x102];
} RacerEffectEntry; /* size 0x104 */
typedef struct MonsterInfoData {
    void *data; /* 0x0 */
    MonsterInfoHeader *header; /* 0x4 */
    void *actions; /* 0x8 */
    RacerEffectEntry *racerEffects; /* 0xC */
} MonsterInfoData;

/* Returns the racer effect record with the given number, or NULL. */
RacerEffectEntry *MonsterInfo_FindRacerEffect(MonsterInfoData *self, s16 id) {
    s32 i;

    for (i = 0; i < self->header->racerEffectCount; i++) {
        if (id == self->racerEffects[i].id) {
            return &self->racerEffects[i];
        }
    }
    return NULL;
}
