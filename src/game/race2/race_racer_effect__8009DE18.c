/* game/race2/race_racer_effect__8009DE18.c: RacerEffect_Start. Belongs to game/race2/race_racer_effect.c, kept apart because its declarations differ from its neighbours'. */
/* 8009DE18 size 0xA4 proven: creates the record's two effects, frame 0 */
#include "wb/race2.h"

extern void *g_effectManager;
typedef struct RacerEffectRecord {
    u8 unk0[8];
    s16 effectId[2]; /* 0x8 -1 none */
} RacerEffectRecord;
void *Effect_dtor(void *self, s16 flags);
void *RaceResource_GetEffectHandle(void *files, s32 id);
void *EffectManager_CreateEffect(void *self, void *handle);

/* Starts the racer effect from frame 0 and creates its two effects. A negative number means there is none. The
 * sound is played later (playSe). */
void RacerEffect_Start(RacerEffect *self) {
    s32 i;
    s32 id;

    self->frame = 0;
    for (i = 0; i < 2; i++) {
        if (self->effect[i] != NULL) {
            Effect_dtor(self->effect[i], 1);
            self->effect[i] = NULL;
        }
        id = ((RacerEffectRecord *) self->record)->effectId[i];
        if (id >= 0) {
            self->effect[i] = EffectManager_CreateEffect(g_effectManager, RaceResource_GetEffectHandle(self->files, id));
        }
    }
    self->seHandle = 0;
    self->playSe = 1;
}
