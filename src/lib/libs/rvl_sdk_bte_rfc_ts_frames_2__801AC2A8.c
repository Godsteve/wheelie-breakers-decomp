/* lib/libs/rvl_sdk_bte_rfc_ts_frames_2__801AC2A8.c: rfc_send_test. Belongs to lib/libs/rvl_sdk_bte_rfc_ts_frames_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801AC2A8 size 0xA8 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -ipa file */
typedef struct BT_HDR { /* size 8, the data follows */
    /* 0x0 */ u16 event;
    /* 0x2 */ u16 len;
    /* 0x4 */ u16 offset;
    /* 0x6 */ u16 layer_specific;
} BT_HDR;
typedef struct tRFC_MCB tRFC_MCB;
void rfc_send_buf_uih(tRFC_MCB *p_mcb, u8 dlci, BT_HDR *p_buf);

#define RFCOMM_EA 0x01
#define RFCOMM_I_CR(is_command) ((is_command) ? 0x02 : 0x00)
#define RFCOMM_MX_TEST 0x20
#define RFCOMM_MX_DLCI 0
#define TEST_OFFSET 16                          /* L2CAP_MIN_OFFSET + RFCOMM_MIN_OFFSET + 2 */

/* sends a test command or its answer; makes room for the header in front of the data */
void rfc_send_test(tRFC_MCB *p_mcb, u8 is_command, BT_HDR *p_buf) {
    u8 *p_data;
    u16 i;
    u8 *p_src;
    u8 *p_dest;

    if (p_buf->offset < TEST_OFFSET) {
        p_src = (u8 *)(p_buf + 1) + p_buf->offset + p_buf->len - 1;
        p_dest = (u8 *)(p_buf + 1) + TEST_OFFSET + p_buf->len - 1;
        for (i = 0; i < p_buf->len; ++i) {
            *p_dest-- = *p_src--;
        }
        p_buf->offset = TEST_OFFSET;
    }
    p_buf->offset -= 2;
    p_data = (u8 *)(p_buf + 1) + p_buf->offset;
    *p_data++ = RFCOMM_EA | RFCOMM_I_CR(is_command) | RFCOMM_MX_TEST;
    *p_data++ = RFCOMM_EA | p_buf->len << 1;
    p_buf->len += 2;
    rfc_send_buf_uih(p_mcb, RFCOMM_MX_DLCI, p_buf);
}
