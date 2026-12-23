/* lib/libs/rvl_sdk_bte_rfc_ts_frames__801ABFBC.c: rfc_send_msc. Belongs to lib/libs/rvl_sdk_bte_rfc_ts_frames.c, kept apart because its declarations differ from its neighbours'. */
/* 801ABFBC size 0x120 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -ipa file -use_lmw_stmw off */
typedef struct BT_HDR { /* size 8, the data follows */
    /* 0x0 */ u16 event;
    /* 0x2 */ u16 len;
    /* 0x4 */ u16 offset;
    /* 0x6 */ u16 layer_specific;
} BT_HDR;
typedef struct tPORT_CTRL {
    /* 0x0 */ u8 modem_signal;
    /* 0x1 */ u8 break_signal;
    /* 0x2 */ u8 discard_buffers;
    /* 0x3 */ u8 break_signal_seq;
    /* 0x4 */ u8 fc;
} tPORT_CTRL;
typedef struct tRFC_MCB tRFC_MCB;
void *GKI_getpoolbuf(u8 pool);
void rfc_send_buf_uih(tRFC_MCB *p_mcb, u8 dlci, BT_HDR *p_buf);

#define RFCOMM_CMD_POOL_ID 2
#define RFCOMM_MSC_OFFSET 12                    /* L2CAP_MIN_OFFSET + RFCOMM_CTRL_FRAME_LEN */
#define RFCOMM_EA 0x01
#define RFCOMM_CR_MASK 0x02
#define RFCOMM_I_CR(is_command) ((is_command) ? 0x02 : 0x00)
#define RFCOMM_MX_MSC 0xE0
#define RFCOMM_MX_DLCI 0
#define MODEM_SIGNAL_DTRDSR 0x01
#define MODEM_SIGNAL_RTSCTS 0x02
#define MODEM_SIGNAL_RI 0x04
#define MODEM_SIGNAL_DCD 0x08
#define RFCOMM_MSC_FC 0x02
#define RFCOMM_MSC_RTC 0x04
#define RFCOMM_MSC_RTR 0x08
#define RFCOMM_MSC_IC 0x40
#define RFCOMM_MSC_DV 0x80
#define RFCOMM_MSC_BREAK_PRESENT 0x02

/* sends the modem status */
void rfc_send_msc(tRFC_MCB *p_mcb, u8 dlci, u8 is_command, tPORT_CTRL *p_pars) {
    BT_HDR *p_buf;
    u8 *p_data;
    u8 signals = p_pars->modem_signal;
    u8 break_duration = p_pars->break_signal;
    u8 len;

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == NULL) {
        return;
    }
    p_buf->offset = RFCOMM_MSC_OFFSET;
    p_data = (u8 *)(p_buf + 1) + p_buf->offset;
    if (break_duration) {
        len = 3;
    } else {
        len = 2;
    }
    *p_data++ = RFCOMM_EA | RFCOMM_I_CR(is_command) | RFCOMM_MX_MSC;
    *p_data++ = RFCOMM_EA | len << 1;
    *p_data++ = RFCOMM_EA | RFCOMM_CR_MASK | (dlci << 2);
    *p_data++ = RFCOMM_EA | (p_pars->fc ? RFCOMM_MSC_FC : 0) | (signals & MODEM_SIGNAL_DTRDSR ? RFCOMM_MSC_RTC : 0)
              | (signals & MODEM_SIGNAL_RTSCTS ? RFCOMM_MSC_RTR : 0) | (signals & MODEM_SIGNAL_RI ? RFCOMM_MSC_IC : 0)
              | (signals & MODEM_SIGNAL_DCD ? RFCOMM_MSC_DV : 0);
    if (break_duration) {
        *p_data++ = RFCOMM_EA | RFCOMM_MSC_BREAK_PRESENT | break_duration << 4;
    }
    p_buf->len = len + 2;
    rfc_send_buf_uih(p_mcb, RFCOMM_MX_DLCI, p_buf);
}
