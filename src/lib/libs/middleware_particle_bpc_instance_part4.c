/* lib/libs/middleware_particle_bpc_instance_part4.c  0x801BE470-0x801BE4F0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 BpcInstance_Alloc(void **arg0);
M2C_UNK BpcInstance_Free();
s32 BpcParticle_Create(s32 arg0, s32 arg1, s32 **arg2);
void BpcParticle_Destroy(void);
s32 BpcParticle_Init(void *arg0, void *arg1, void *arg2);

/* 801BE470 size 0x7C likely: entry 1 of table 803B5E20 */
s32 BpcParticle_Create(s32 arg0, s32 arg1, s32 **arg2) {
    s32 temp_r3;

    temp_r3 = BpcInstance_Alloc((void **) arg2);
    if (temp_r3 == 0) {
        **arg2 = 1;
        BpcParticle_Init(*arg2, (void *) arg1, (void *) arg0);
    }
    return temp_r3;
}

/* 801BE4EC size 0x4 likely: entry 1 of table 803B5E38 */
void BpcParticle_Destroy(void) {
    BpcInstance_Free();
}
