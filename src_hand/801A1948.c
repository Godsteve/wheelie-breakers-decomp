/* wb-cc: GC/3.0a5 */
/* wb-flags: -ipa file */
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

enum { L2CEVT_L2CA_DISCONNECT_REQ = 26 };

void LogMsg_1(u32 type, const char *text, u32 p1);
tL2C_CCB *l2cu_find_ccb_by_cid(tL2C_LCB *p_lcb, u16 local_cid);
void l2c_csm_execute(tL2C_CCB *p_ccb, u16 event, void *p_data);

/* asks the other side to close a channel */
u8 L2CA_DisconnectReq(u16 cid) {
    tL2C_CCB *p_ccb;

    if (l2cb.l2cap_trace_level >= BT_TRACE_LEVEL_API) {
        LogMsg_1(0x80002, "L2CA_DisconnectReq()  CID: 0x%04x", cid);
    }
    if ((p_ccb = l2cu_find_ccb_by_cid(NULL, cid)) == NULL) {
        if (l2cb.l2cap_trace_level >= BT_TRACE_LEVEL_WARNING) {
            LogMsg_1(0x80001, "L2CAP - no CCB for L2CA_disc_req, CID: %d", cid);
        }
        return 0;
    }
    l2c_csm_execute(p_ccb, L2CEVT_L2CA_DISCONNECT_REQ, NULL);
    return 1;
}
