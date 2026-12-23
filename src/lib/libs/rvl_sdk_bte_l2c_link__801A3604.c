/* lib/libs/rvl_sdk_bte_l2c_link__801A3604.c: l2c_link_sec_comp. Belongs to lib/libs/rvl_sdk_bte_l2c_link.c, kept apart because its declarations differ from its neighbours'. */
/* 801A3604 size 0xB4 proven: string */
#include "wb/libs.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -ipa file */
typedef struct tL2C_CONN_INFO { /* size 0x10 */
    u8 bd_addr[6];              /* 0x0 */
    u8 status;                  /* 0x6 */
    u16 psm;                    /* 0x8 */
    u16 l2cap_result;           /* 0xA */
    u16 l2cap_status;           /* 0xC */
    u16 remote_cid;             /* 0xE */
} tL2C_CONN_INFO;

typedef struct tL2C_RCB tL2C_RCB;
typedef struct tL2C_CCB {       /* one channel, size 0x7C */
    u8 in_use;                  /* 0x00 */
    s32 chnl_state;             /* 0x04 */
    struct tL2C_CCB *p_next_ccb;/* 0x08 */
    struct tL2C_CCB *p_prev_ccb;/* 0x0C */
    struct tL2C_LCB *p_lcb;     /* 0x10 */
    u16 local_cid;              /* 0x14 */
    u16 remote_cid;             /* 0x16 */
    u8 timer_entry[0x18];       /* 0x18 */
    tL2C_RCB *p_rcb;            /* 0x30 */
    u8 config_done;             /* 0x34 */
    u8 local_id;                /* 0x35 */
    u8 remote_id;               /* 0x36 */
    u8 unk37[0x45];             /* 0x37 */
} tL2C_CCB;

typedef void tL2CA_ECHO_RSP_CB(u16 result);
typedef struct tL2C_LCB {       /* one link, size 0x5C */
    u8 in_use;                  /* 0x00 */
    s32 link_state;             /* 0x04 */
    tL2C_CCB *p_first_ccb;      /* 0x08 */
    tL2C_CCB *p_last_ccb;       /* 0x0C */
    u8 timer_entry[0x18];       /* 0x10 */
    u16 handle;                 /* 0x28 */
    u8 unk2A[0x2A];             /* 0x2A */
    tL2CA_ECHO_RSP_CB *p_echo_rsp_cb;   /* 0x54 */
    u16 idle_timeout;           /* 0x58 */
    u8 acl_priority;            /* 0x5A */
} tL2C_LCB;

typedef struct tL2C_CB {        /* size 0x7E8 */
    u8 l2cap_trace_level;       /* 0x000 */
    u8 unk001[0x7E7];
} tL2C_CB;
extern tL2C_CB l2cb;

enum { BT_TRACE_LEVEL_ERROR = 1, BT_TRACE_LEVEL_WARNING = 2, BT_TRACE_LEVEL_API = 3 };

#define L2CEVT_SEC_COMP 7
#define L2CEVT_SEC_COMP_NEG 8

void *memcpy(void *dst, const void *src, unsigned long size);
void LogMsg_0(u32 type, const char *text);
tL2C_LCB *l2cu_find_lcb_by_bd_addr(u8 *p_bda);
void l2c_csm_execute(tL2C_CCB *p_ccb, u16 event, void *p_data);

/* the security check of a device is finished (status 0 = passed); tells all channels of the link */
void l2c_link_sec_comp(u8 *p_bda, void *p_ref_data, u8 status) {
    tL2C_CONN_INFO ci;
    tL2C_LCB *p_lcb;
    tL2C_CCB *p_ccb;
    tL2C_CCB *p_next_ccb;
    u8 event;

    ci.status = status;
    memcpy(ci.bd_addr, p_bda, sizeof(ci.bd_addr));
    p_lcb = l2cu_find_lcb_by_bd_addr(p_bda);
    if (!p_lcb) {
        if (l2cb.l2cap_trace_level >= BT_TRACE_LEVEL_WARNING) {
            LogMsg_0(0x80001, "L2CAP got sec_comp for unknown BD_ADDR");
        }
        return;
    }
    for (p_ccb = p_lcb->p_first_ccb; p_ccb; p_ccb = p_next_ccb) {
        p_next_ccb = p_ccb->p_next_ccb;
        event = status == 0 ? L2CEVT_SEC_COMP : L2CEVT_SEC_COMP_NEG;
        l2c_csm_execute(p_ccb, event, &ci);
    }
}
