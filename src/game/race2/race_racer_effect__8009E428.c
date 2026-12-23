/* game/race2/race_racer_effect__8009E428.c: RacerEffect_IsEnd. Belongs to game/race2/race_racer_effect.c, kept apart because its declarations differ from its neighbours'. */
/* 8009E428 size 0x24 proven: frame past record+2 */
#include "wb/race2.h"

typedef struct RacerEffectRecord {
    u8 unk0[2];
    s16 lastFrame; /* 0x2 */
    u8 unk4[4];
    s16 effectId[2]; /* 0x8 -1 none */
    u8 unkC[0x2C];
    s16 modelStart; /* 0x38 */
} RacerEffectRecord;

/* Returns 1 when the racer effect is over. */
s32 RacerEffect_IsEnd(RacerEffect *self) {
    return self->frame > ((RacerEffectRecord *) self->record)->lastFrame;
}
