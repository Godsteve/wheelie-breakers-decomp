/* lib/libs/middleware_particle_bpc_instance.c  0x801BD58C-0x801BD5A0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void BpcNode_PushChild(void *arg0, void *arg1);

/* 801BD58C size 0x14 likely: position in the library object order, behaviour and call structure */
void BpcNode_PushChild(void *arg0, void *arg1) {
    M2C_FIELD(arg1, void **, 0x10) = arg0;
    M2C_FIELD(arg1, void **, 0x14) = (void *) M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(arg0, void **, 0x18) = arg1;
}
