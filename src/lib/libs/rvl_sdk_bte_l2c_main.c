/* lib/libs/rvl_sdk_bte_l2c_main.c  0x801A52B8-0x801A5308. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK l2c_csm_execute(s32, M2C_UNK, M2C_UNK);
M2C_UNK l2c_link_timeout(s32);
M2C_UNK l2c_process_held_packets(M2C_UNK);
void l2c_process_timeout(void *arg0);

/* 801A52B8 size 0x50 likely: position in the library object order, behaviour and call structure */
void l2c_process_timeout(void *arg0) {
    u16 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u16 *, 0x14);
    switch ((s32) temp_r0) {                        /* irregular */
    case 0x2:
        l2c_link_timeout(M2C_FIELD(arg0, s32 *, 0x10));
        return;
    case 0x3:
        l2c_csm_execute(M2C_FIELD(arg0, s32 *, 0x10), 0x1E, 0);
        return;
    case 0x4:
        l2c_process_held_packets(1);
        return;
    case 0x49:
        return;
    }
}
