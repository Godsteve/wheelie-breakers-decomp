/* game/race1/race_race_resource_part4.c  0x8004A7DC-0x8004A850. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 EffectList_GetEntryC(void *arg0, s32 arg1);
void *File_GetData(void *file);
void *RaceResource_GetCommonEffectHandle(RaceResource *self, s32 cardNo);
void *RaceResource_GetEffectHandle(RaceResource *self, s32 effectNo);
s32 RaceResource_GetEffectListEntry(RaceResource *self, s16 arg1);
void *RaceResource_GetModelEffectFile(RaceResource *self, s32 effectNo);

/* 8004A7DC size 0x2C tested: live test: The callers are the boost, the tyre effects and the return of a monster, with fixed small numbers. No card number is ever passed. The parameter and field names (cardNo, cardEffectIndex) sho */
/* Returns the effect handle for one of the 12 common race effects, or -1 when the effect list does not have it.
 * The parameter is the number of the common effect, not a card number. */
void *RaceResource_GetCommonEffectHandle(RaceResource *self, s32 cardNo) {
    s32 effectNo = self->cardEffectIndex[cardNo];

    if (effectNo >= 0) {
        return ((void **)self->effectHandles)[effectNo];
    }
    return (void *)-1;
}

/* 8004A808 size 0x10 tested: effect handle table +0x51C | live: off: the light effect of a summon is gone */
/* Returns the handle of an effect of the race. The number is its place in the effect list and is not checked. */
void *RaceResource_GetEffectHandle(RaceResource *self, s32 effectNo) {
    return ((void **)self->effectHandles)[effectNo];
}

/* 8004A818 size 0x2C likely: model effect table +0x53C with count check | live: ran only where expected */
/* Returns the file of a model that belongs to an effect, or NULL when the number is out of range. */
void *RaceResource_GetModelEffectFile(RaceResource *self, s32 effectNo) {
    if (effectNo >= 0 && effectNo < self->modelEffectCount) {
        return File_GetData(((void **)self->modelEffects)[effectNo]);
    }
    return NULL;
}

/* 8004A844 size 0xC likely: entry of the effect list object | live: ran only where expected */
s32 RaceResource_GetEffectListEntry(RaceResource *self, s16 arg1) {
    return EffectList_GetEntryC(self->effectList, (s32) arg1);
}
