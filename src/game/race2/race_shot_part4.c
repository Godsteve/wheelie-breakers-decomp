/* game/race2/race_shot_part4.c  0x8009C658-0x8009C7A4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

AnmSet *AnmSet_ctorIndex(AnmSet *self, void *file, void *model, s32 index, s32 loop);
void *EffectManager_CreateEffect(void *self, void *handle);
void Model_ClearOutlineIds(void *self);
void *Model_ctorFile(void *self, void *file, s32 index);
void *RaceResource_GetEffectHandle(void *files, s32 index);
void *RaceResource_GetModelEffectFile(void *files, s32 index);
void Shot_Release(Shot *self);
void Shot_SetupVisual(Shot *self, s32 phase);
extern void *g_effectManager;
void *operator_new(u32 size, s32 heap);

/* 8009C658 size 0x14C proven: creates model, AnmSet, effect for phase 0 or 1 */
/* Creates model and effect for one phase of a projectile. Old ones are deleted first; a negative number in the
 * record means there is none. */
void Shot_SetupVisual(Shot *self, s32 phase) {
    Vec3f modelScale;
    Vec3f effectScale;
    f32 scale;
    s32 index;

    if (self->record != NULL) {
        /* Delete model and effect of the last phase. */
        Shot_Release(self);
        index = self->record->modelIndex[phase];
        if (index >= 0) {
            void *file = RaceResource_GetModelEffectFile(self->files, index);
            void *model = operator_new(0x34, 1);
            AnmSet *anmSet;
            if (model != NULL) {
                model = Model_ctorFile(model, file, 0);
            }
            self->model = model;
            Model_ClearOutlineIds(self->model);
            anmSet = operator_new(sizeof(AnmSet), 1);
            if (anmSet != NULL) {
                anmSet = AnmSet_ctorIndex(anmSet, file, self->model, 0, 1);
            }
            self->anmSet = anmSet;
        }
        /* The effect. */
        index = self->record->effectIndex[phase];
        if (index >= 0) {
            self->effect = EffectManager_CreateEffect(g_effectManager, RaceResource_GetEffectHandle(self->files, index));
        }
        /* Sizes are stored in tenths. */
        scale = 0.1f * self->record->modelScale[phase];
        modelScale.x = scale;
        modelScale.y = scale;
        modelScale.z = scale;
        self->modelScale.x = modelScale.x;
        self->modelScale.y = modelScale.y;
        self->modelScale.z = modelScale.z;
        self->effectScaleBase = 0.1f * self->record->effectScale[phase];
        effectScale.x = self->effectScaleBase;
        effectScale.y = self->effectScaleBase;
        effectScale.z = self->effectScaleBase;
        self->effectScale.x = effectScale.x;
        self->effectScale.y = effectScale.y;
        self->effectScale.z = effectScale.z;
    }
}
