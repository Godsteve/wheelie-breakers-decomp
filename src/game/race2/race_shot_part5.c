/* game/race2/race_shot_part5.c  0x8009C94C-0x8009CA24. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *AnmSet_dtor(AnmSet *self, s32 arg1);
s32 *Effect_dtor(s32 *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void Shot_Release(Shot *self);
u8 *SoundManager_Stop(void *arg0, u32 *arg1, s32 arg2);
extern void *gSoundManager;
void operator_delete_array(s32 arg0);

/* 8009C94C size 0xD8 proven: frees model, anim, effect, resource, SE */
void Shot_Release(Shot *self) {
    AnmSet *temp_r3;
    void *temp_r0;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;

    temp_r0 = self->model;
    if (temp_r0 != NULL) {
        Model_dtor(temp_r0, 1);
        self->model = NULL;
    }
    temp_r3 = self->anmSet;
    if (temp_r3 != NULL) {
        AnmSet_dtor(temp_r3, 1);
        self->anmSet = NULL;
    }
    temp_r3_2 = self->effect;
    if (temp_r3_2 != NULL) {
        Effect_dtor((s32 *) temp_r3_2, 1);
        self->effect = NULL;
    }
    temp_r3_3 = self->res;
    if (temp_r3_3 != NULL) {
        G3dResource_dtor((s32 *) temp_r3_3, 1);
        self->res = NULL;
    }
    temp_r3_4 = self->buf;
    if (temp_r3_4 != NULL) {
        operator_delete_array((s32) temp_r3_4);
        self->buf = NULL;
    }
    if ((s32) self->seHandle != 0) {
        SoundManager_Stop(gSoundManager, (u32 *) &self->seHandle, 5);
        self->seHandle = 0;
    }
}
