/* lib/libs/middleware_particle_bpc_loader__801B7920.c: Bpc_LoadBurstEmission. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B7920 size 0x1D8 likely: emission type 2, allocates key blocks */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

s32 BpcKeyBlock_Alloc(BpcKey **out, u32 count);

#define BPC_BURST_MAX 64

/* Reads a burst emission from the effect file: at each key time a given number of particles is created. Returns
 * the position behind the data, or NULL when there are too many keys or no memory for them. */
u32 *Bpc_LoadBurstEmission(BpcEmission *self, u32 *data) {
    s32 cycles;
    s32 created;
    f32 period;
    u32 count;
    BpcKey *key;
    u32 i;

    /* 1 = burst */
    self->type = 1;
    created = Bpc_ReadS32(&data[1]);
    Bpc_StoreF32(&period, *(f32 *) &data[2]);
    cycles = Bpc_ReadS32(&data[0]);
    self->cycles = cycles;
    self->count = created;
    /* times are stored in ticks; one time unit of the file is 200 ticks unless Bpc_Load has set another number */
    self->period = (s32) period * lbl_803B1D90;
    /* number of keys; it is kept in delayRange */
    count = Bpc_ReadU32(&data[3]);
    data = SKIP(data, 0x10);
    self->delayRange = count;
    if (count >= BPC_BURST_MAX) {
        return NULL;
    }
    if (BpcKeyBlock_Alloc(&self->keys, count) != BPC_OK) {
        return NULL;
    }
    key = self->keys;
    for (i = 0; i < count; i++) {
        f32 time;

        /* each key: how many to create, then when */
        key->value.count = (s32) Bpc_ReadF32(*(f32 *) &data[0]);
        key->value.words[1] = 0;
        key->value.words[2] = 0;
        key->value.words[3] = 0;
        time = Bpc_ReadF32(*(f32 *) &data[1]);
        key->time.tick = (u32) time * lbl_803B1D90;
        data = SKIP(data, 8);
        key++;
    }
    return data;
}
