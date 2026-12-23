/* lib/sdk/trk_udp_cc.c  0x80165B98-0x80165BE0. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 udp_cc_close(void);
s32 udp_cc_initialize(void);
s32 udp_cc_open(void);
s32 udp_cc_peek(void);
s32 udp_cc_post_stop(void);
s32 udp_cc_pre_continue(void);
s32 udp_cc_read(void);
s32 udp_cc_shutdown(void);
s32 udp_cc_write(void);

/* 80165B98 size 0x8 proven: decomp-toolkit library signature match */
s32 udp_cc_post_stop(void) {
    return -1;
}

/* 80165BA0 size 0x8 proven: decomp-toolkit library signature match */
s32 udp_cc_pre_continue(void) {
    return -1;
}

/* 80165BA8 size 0x8 proven: decomp-toolkit library signature match */
s32 udp_cc_peek(void) {
    return 0;
}

/* 80165BB0 size 0x8 proven: decomp-toolkit library signature match */
s32 udp_cc_write(void) {
    return 0;
}

/* 80165BB8 size 0x8 proven: decomp-toolkit library signature match */
s32 udp_cc_read(void) {
    return 0;
}

/* 80165BC0 size 0x8 proven: decomp-toolkit library signature match */
s32 udp_cc_close(void) {
    return -1;
}

/* 80165BC8 size 0x8 proven: decomp-toolkit library signature match */
s32 udp_cc_open(void) {
    return -1;
}

/* 80165BD0 size 0x8 proven: decomp-toolkit library signature match */
s32 udp_cc_shutdown(void) {
    return -1;
}

/* 80165BD8 size 0x8 proven: decomp-toolkit library signature match */
s32 udp_cc_initialize(void) {
    return -1;
}
