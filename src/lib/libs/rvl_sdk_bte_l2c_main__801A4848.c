/* lib/libs/rvl_sdk_bte_l2c_main__801A4848.c: process_l2cap_cmd. Belongs to lib/libs/rvl_sdk_bte_l2c_main.c, kept apart because its declarations differ from its neighbours'. */
/* 801A4848 size 0xA70 proven: string */
#include "wb/libs.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -ipa file -use_lmw_stmw off */
#define u32 unsigned long       /* as in the original library */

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

typedef struct FLOW_SPEC {
    u8 qos_flags;               /* 0x00 */
    u8 service_type;            /* 0x01 */
    u32 token_rate;             /* 0x04 */
    u32 token_bucket_size;      /* 0x08 */
    u32 peak_bandwidth;         /* 0x0C */
    u32 latency;                /* 0x10 */
    u32 delay_variation;        /* 0x14 */
} FLOW_SPEC;

typedef struct tL2CAP_FCR_OPTS {
    u8 mode;                    /* 0x0 */
    u8 tx_win_sz;               /* 0x1 */
    u8 max_transmit;            /* 0x2 */
    u16 rtrans_tout;            /* 0x4 */
    u16 mon_tout;               /* 0x6 */
    u16 mps;                    /* 0x8 */
    u8 tx_pool_id;              /* 0xA */
    u16 tx_buf_sz;              /* 0xC */
    u8 rx_pool_id;              /* 0xE */
} tL2CAP_FCR_OPTS;

typedef struct tL2CAP_CFG_INFO { /* size 0x3C */
    u16 result;                 /* 0x00 */
    u8 mtu_present;             /* 0x02 */
    u16 mtu;                    /* 0x04 */
    u8 qos_present;             /* 0x06 */
    FLOW_SPEC qos;              /* 0x08 */
    u8 flush_to_present;        /* 0x20 */
    u16 flush_to;               /* 0x22 */
    u8 fcr_present;             /* 0x24 */
    tL2CAP_FCR_OPTS fcr;        /* 0x26 */
    u16 cong_param;             /* 0x36 */
    u16 flags;                  /* 0x38 */
} tL2CAP_CFG_INFO;

typedef struct tBTU_CB {        /* size 0x84 */
    u8 unk00[0x7E];
    u16 hcit_acl_pkt_size;      /* 0x7E */
    u16 controller_cmd_window;  /* 0x80 */
    u8 reset_complete;          /* 0x82 */
} tBTU_CB;
extern tBTU_CB btu_cb;

enum {                          /* commands */
    L2CAP_CMD_REJECT = 1, L2CAP_CMD_CONN_REQ, L2CAP_CMD_CONN_RSP, L2CAP_CMD_CONFIG_REQ, L2CAP_CMD_CONFIG_RSP, L2CAP_CMD_DISC_REQ,
    L2CAP_CMD_DISC_RSP, L2CAP_CMD_ECHO_REQ, L2CAP_CMD_ECHO_RSP, L2CAP_CMD_INFO_REQ, L2CAP_CMD_INFO_RSP
};
enum { L2CAP_CMD_REJ_NOT_UNDERSTOOD, L2CAP_CMD_REJ_MTU_EXCEEDED, L2CAP_CMD_REJ_INVALID_CID };
enum { L2CAP_CONN_OK = 0, L2CAP_CONN_PENDING = 1, L2CAP_CONN_NO_PSM = 2, L2CAP_CONN_NO_RESOURCES = 4 };
enum { L2CAP_CFG_OK = 0 };
enum { L2CAP_CFG_TYPE_MTU = 1, L2CAP_CFG_TYPE_FLUSH_TOUT, L2CAP_CFG_TYPE_QOS, L2CAP_CFG_TYPE_FCR };
enum { L2CAP_PING_RESULT_OK = 0 };
enum {                          /* events of a channel */
    L2CEVT_LP_DISCONNECT_IND = 3, L2CEVT_L2CAP_CONNECT_REQ = 10, L2CEVT_L2CAP_CONNECT_RSP, L2CEVT_L2CAP_CONNECT_RSP_PND,
    L2CEVT_L2CAP_CONNECT_RSP_NEG, L2CEVT_L2CAP_CONFIG_REQ, L2CEVT_L2CAP_CONFIG_RSP, L2CEVT_L2CAP_CONFIG_RSP_NEG,
    L2CEVT_L2CAP_DISCONNECT_REQ, L2CEVT_L2CAP_DISCONNECT_RSP
};
#define L2CAP_CONFIG_REQ_LEN 4
#define L2CAP_CFG_OPTION_OVERHEAD 2

/* reads a number (lowest byte first) and moves the pointer behind it */
#define STREAM_TO_UINT8(p, out) do { *(out) = (u8)(*(p)); (p) += 1; } while (0)
#define STREAM_TO_UINT16(p, out) do { *(out) = 0 + ((u16)(*((p) + 0)) << 0) + ((u16)(*((p) + 1)) << 8); (p) += 2; } while (0)
#define STREAM_TO_UINT32(p, out) do { *(out) = 0 + ((u32)(*((p) + 0)) << 0) + ((u32)(*((p) + 1)) << 8) + ((u32)(*((p) + 2)) << 16) + ((u32)(*((p) + 3)) << 24); (p) += 4; } while (0)

#define L2CAP_LOG(level, call) do { if (l2cb.l2cap_trace_level >= (level)) { call; } } while (0)
#define L2CAP_ERROR0(text) L2CAP_LOG(BT_TRACE_LEVEL_ERROR, LogMsg_0(0x80000, text))
#define L2CAP_WARNING1(text, a) L2CAP_LOG(BT_TRACE_LEVEL_WARNING, LogMsg_1(0x80001, text, a))
#define L2CAP_WARNING2(text, a, b) L2CAP_LOG(BT_TRACE_LEVEL_WARNING, LogMsg_2(0x80001, text, a, b))
#define L2CAP_WARNING3(text, a, b, c) L2CAP_LOG(BT_TRACE_LEVEL_WARNING, LogMsg_3(0x80001, text, a, b, c))

void LogMsg_0(u32 type, const char *text);
void LogMsg_1(u32 type, const char *text, u32 p1);
void LogMsg_2(u32 type, const char *text, u32 p1, u32 p2);
void LogMsg_3(u32 type, const char *text, u32 p1, u32 p2, u32 p3);
tL2C_CCB *l2cu_allocate_ccb(tL2C_LCB *p_lcb);
tL2C_CCB *l2cu_find_ccb_by_cid(tL2C_LCB *p_lcb, u16 local_cid);
tL2C_RCB *l2cu_find_rcb_by_psm(u16 psm);
void l2cu_reject_connection(tL2C_LCB *p_lcb, u16 remote_cid, u8 remote_id, u16 result);
void l2cu_send_peer_cmd_reject(tL2C_LCB *p_lcb, u16 reason, u8 remote_id, u16 p1, u16 p2);
void l2cu_send_peer_config_rej(tL2C_CCB *p_ccb, u8 *p_data, u16 data_len, u16 rej_len);
void l2cu_send_peer_disc_rsp(tL2C_LCB *p_lcb, u8 remote_id, u16 local_cid, u16 remote_cid);
void l2cu_send_peer_echo_rsp(tL2C_LCB *p_lcb, u8 id, u8 *p_data, u16 data_len);
void l2cu_send_peer_info_rsp(tL2C_LCB *p_lcb, u8 remote_id, u16 info_type);
void l2c_csm_execute(tL2C_CCB *p_ccb, u16 event, void *p_data);

/* Texts of l2c_rcv_acl_data, the function in front of this one. The compiler reaches all texts of the file from the first one. */
__declspec(force_export) static char textPacketStart[] = "L2CAP - expected pkt start, got: %d";
__declspec(force_export) static char textHolding[] = "L2CAP - holding ACL for unknown handle:%d ls:%d cid:%d opcode:%d cur count:%d";
__declspec(force_export) static char textUnknownCid[] = "L2CAP - unknown CID: %d";
__declspec(force_export) static char textHciHeader[] = "L2CAP - got incorrect hci header";
__declspec(force_export) static char textBadLength[] = "L2CAP - bad length in pkt. Exp: %d  Act: %d";
__declspec(force_export) static char textConnectionless[] = "GOT CONNECTIONLESS DATA PSM:%d";

/* handles the commands of a received packet that manage the channels of a link */
void process_l2cap_cmd(tL2C_LCB *p_lcb, u8 *p, u16 pkt_len) {
    u8 *p_pkt_end;
    u8 *p_next_cmd;
    u8 *p_cfg_end;
    u8 *p_cfg_start;
    u8 cmd_code;
    u8 cfg_code;
    u8 cfg_len;
    u8 id;
    tL2C_CONN_INFO con_info;
    tL2CAP_CFG_INFO cfg_info;
    u16 rej_reason;
    u16 rej_mtu;
    u16 lcid;
    u16 rcid;
    u16 info_type;
    tL2C_CCB *p_ccb;
    tL2C_RCB *p_rcb;
    u8 cfg_rej;
    u16 cfg_rej_len;
    u16 cmd_len;

    p_next_cmd = p;
    p_pkt_end = p + pkt_len;

    while (1) {
        if ((p = p_next_cmd) > p_pkt_end - 4) {
            break;
        }

        STREAM_TO_UINT8(p, &cmd_code);
        STREAM_TO_UINT8(p, &id);
        STREAM_TO_UINT16(p, &cmd_len);

        if ((p_next_cmd = p + cmd_len) > p_pkt_end) {
            L2CAP_WARNING3("Command len bad  pkt_len: %d  cmd_len: %d  code: %d", pkt_len, cmd_len, cmd_code);
            break;
        }

        switch (cmd_code) {
        case L2CAP_CMD_REJECT:
            STREAM_TO_UINT16(p, &rej_reason);

            if (rej_reason == L2CAP_CMD_REJ_MTU_EXCEEDED) {
                STREAM_TO_UINT16(p, &rej_mtu);

                L2CAP_WARNING2("L2CAP - MTU rej Handle: %d MTU: %d", p_lcb->handle, rej_mtu);
            }

            if (rej_reason == L2CAP_CMD_REJ_INVALID_CID) {
                STREAM_TO_UINT16(p, &rcid);
                STREAM_TO_UINT16(p, &lcid);

                L2CAP_WARNING2("L2CAP - rej with CID invalid, LCID: %d RCID: %d", lcid, rcid);

                if (((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) != NULL) && p_ccb->remote_cid == rcid) {
                    l2c_csm_execute(p_ccb, L2CEVT_LP_DISCONNECT_IND, NULL);
                }
            }

            break;

        case L2CAP_CMD_CONN_REQ:
            STREAM_TO_UINT16(p, &con_info.psm);
            STREAM_TO_UINT16(p, &rcid);

            if ((p_rcb = l2cu_find_rcb_by_psm(con_info.psm)) == NULL) {
                L2CAP_WARNING1("L2CAP - rcvd conn req for unknown PSM: %d", con_info.psm);
                l2cu_reject_connection(p_lcb, rcid, id, L2CAP_CONN_NO_PSM);
                break;
            }

            if ((p_ccb = l2cu_allocate_ccb(p_lcb)) == NULL) {
                L2CAP_ERROR0("L2CAP - unable to allocate CCB");
                l2cu_reject_connection(p_lcb, rcid, id, L2CAP_CONN_NO_RESOURCES);
                break;
            }

            p_ccb->remote_id = id;
            p_ccb->p_rcb = p_rcb;
            p_ccb->remote_cid = rcid;

            l2c_csm_execute(p_ccb, L2CEVT_L2CAP_CONNECT_REQ, &con_info);
            break;

        case L2CAP_CMD_CONN_RSP:
            STREAM_TO_UINT16(p, &con_info.remote_cid);
            STREAM_TO_UINT16(p, &lcid);
            STREAM_TO_UINT16(p, &con_info.l2cap_result);
            STREAM_TO_UINT16(p, &con_info.l2cap_status);

            if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) == NULL) {
                L2CAP_WARNING2("L2CAP - no CCB for conn rsp, LCID: %d RCID: %d", lcid, con_info.remote_cid);
                break;
            }
            if (p_ccb->local_id != id) {
                L2CAP_WARNING2("L2CAP - con rsp - bad ID. Exp: %d Got: %d", p_ccb->local_id, id);
                break;
            }

            if (con_info.l2cap_result == L2CAP_CONN_OK) {
                l2c_csm_execute(p_ccb, L2CEVT_L2CAP_CONNECT_RSP, &con_info);
            } else if (con_info.l2cap_result == L2CAP_CONN_PENDING) {
                l2c_csm_execute(p_ccb, L2CEVT_L2CAP_CONNECT_RSP_PND, &con_info);
            } else {
                l2c_csm_execute(p_ccb, L2CEVT_L2CAP_CONNECT_RSP_NEG, &con_info);
            }

            break;

        case L2CAP_CMD_CONFIG_REQ:
            p_cfg_end = p + cmd_len;
            cfg_rej = 0;
            cfg_rej_len = 0;

            STREAM_TO_UINT16(p, &lcid);
            STREAM_TO_UINT16(p, &cfg_info.flags);

            p_cfg_start = p;

            cfg_info.flush_to_present = cfg_info.mtu_present = cfg_info.qos_present = cfg_info.fcr_present = 0;

            while (p < p_cfg_end) {
                STREAM_TO_UINT8(p, &cfg_code);
                STREAM_TO_UINT8(p, &cfg_len);

                switch (cfg_code & 0x7f) {
                case L2CAP_CFG_TYPE_MTU:
                    cfg_info.mtu_present = 1;
                    STREAM_TO_UINT16(p, &cfg_info.mtu);
                    break;

                case L2CAP_CFG_TYPE_FLUSH_TOUT:
                    cfg_info.flush_to_present = 1;
                    STREAM_TO_UINT16(p, &cfg_info.flush_to);
                    break;

                case L2CAP_CFG_TYPE_QOS:
                    cfg_info.qos_present = 1;
                    STREAM_TO_UINT8(p, &cfg_info.qos.qos_flags);
                    STREAM_TO_UINT8(p, &cfg_info.qos.service_type);
                    STREAM_TO_UINT32(p, &cfg_info.qos.token_rate);
                    STREAM_TO_UINT32(p, &cfg_info.qos.token_bucket_size);
                    STREAM_TO_UINT32(p, &cfg_info.qos.peak_bandwidth);
                    STREAM_TO_UINT32(p, &cfg_info.qos.latency);
                    STREAM_TO_UINT32(p, &cfg_info.qos.delay_variation);
                    break;

                case L2CAP_CFG_TYPE_FCR:
                    cfg_info.fcr_present = 1;
                    STREAM_TO_UINT8(p, &cfg_info.fcr.mode);
                    STREAM_TO_UINT8(p, &cfg_info.fcr.tx_win_sz);
                    STREAM_TO_UINT8(p, &cfg_info.fcr.max_transmit);
                    STREAM_TO_UINT16(p, &cfg_info.fcr.rtrans_tout);
                    STREAM_TO_UINT16(p, &cfg_info.fcr.mon_tout);
                    STREAM_TO_UINT16(p, &cfg_info.fcr.mps);
                    break;

                default:
                    if (cfg_len + L2CAP_CFG_OPTION_OVERHEAD <= cmd_len) {
                        p += cfg_len;

                        if (!(cfg_code & 0x80)) {
                            cfg_rej_len += cfg_len + L2CAP_CFG_OPTION_OVERHEAD;
                            cfg_rej = 1;
                        }
                    } else {
                        p = p_cfg_end;
                    }

                    break;
                }
            }

            if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) != NULL) {
                p_ccb->remote_id = id;

                if (cfg_rej) {
                    l2cu_send_peer_config_rej(p_ccb, p_cfg_start, (u16)(cmd_len - L2CAP_CONFIG_REQ_LEN), cfg_rej_len);
                } else {
                    l2c_csm_execute(p_ccb, L2CEVT_L2CAP_CONFIG_REQ, &cfg_info);
                }
            } else {
                l2cu_send_peer_cmd_reject(p_lcb, L2CAP_CMD_REJ_INVALID_CID, id, 0, 0);
            }
            break;

        case L2CAP_CMD_CONFIG_RSP:
            p_cfg_end = p + cmd_len;
            STREAM_TO_UINT16(p, &lcid);
            STREAM_TO_UINT16(p, &cfg_info.flags);
            STREAM_TO_UINT16(p, &cfg_info.result);

            cfg_info.flush_to_present = cfg_info.mtu_present = cfg_info.qos_present = 0;
            cfg_info.fcr_present = 0;

            while (p < p_cfg_end) {
                STREAM_TO_UINT8(p, &cfg_code);
                STREAM_TO_UINT8(p, &cfg_len);

                switch (cfg_code & 0x7f) {
                case L2CAP_CFG_TYPE_MTU:
                    cfg_info.mtu_present = 1;
                    STREAM_TO_UINT16(p, &cfg_info.mtu);
                    break;

                case L2CAP_CFG_TYPE_FLUSH_TOUT:
                    cfg_info.flush_to_present = 1;
                    STREAM_TO_UINT16(p, &cfg_info.flush_to);
                    break;

                case L2CAP_CFG_TYPE_QOS:
                    cfg_info.qos_present = 1;
                    STREAM_TO_UINT8(p, &cfg_info.qos.qos_flags);
                    STREAM_TO_UINT8(p, &cfg_info.qos.service_type);
                    STREAM_TO_UINT32(p, &cfg_info.qos.token_rate);
                    STREAM_TO_UINT32(p, &cfg_info.qos.token_bucket_size);
                    STREAM_TO_UINT32(p, &cfg_info.qos.peak_bandwidth);
                    STREAM_TO_UINT32(p, &cfg_info.qos.latency);
                    STREAM_TO_UINT32(p, &cfg_info.qos.delay_variation);
                    break;

                case L2CAP_CFG_TYPE_FCR:
                    cfg_info.fcr_present = 1;
                    STREAM_TO_UINT8(p, &cfg_info.fcr.mode);
                    STREAM_TO_UINT8(p, &cfg_info.fcr.tx_win_sz);
                    STREAM_TO_UINT8(p, &cfg_info.fcr.max_transmit);
                    STREAM_TO_UINT16(p, &cfg_info.fcr.rtrans_tout);
                    STREAM_TO_UINT16(p, &cfg_info.fcr.mon_tout);
                    STREAM_TO_UINT16(p, &cfg_info.fcr.mps);
                    break;
                }
            }

            if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) != NULL) {
                if (p_ccb->local_id != id) {
                    L2CAP_WARNING2("L2CAP - cfg rsp - bad ID. Exp: %d Got: %d", p_ccb->local_id, id);
                    break;
                }

                if (cfg_info.result == L2CAP_CFG_OK) {
                    l2c_csm_execute(p_ccb, L2CEVT_L2CAP_CONFIG_RSP, &cfg_info);
                } else {
                    l2c_csm_execute(p_ccb, L2CEVT_L2CAP_CONFIG_RSP_NEG, &cfg_info);
                }
            } else {
                L2CAP_WARNING1("L2CAP - rcvd cfg rsp for unknown CID: %d", lcid);
            }
            break;

        case L2CAP_CMD_DISC_REQ:
            STREAM_TO_UINT16(p, &lcid);
            STREAM_TO_UINT16(p, &rcid);

            if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) != NULL) {
                if (p_ccb->remote_cid == rcid) {
                    p_ccb->remote_id = id;
                    l2c_csm_execute(p_ccb, L2CEVT_L2CAP_DISCONNECT_REQ, &con_info);
                }
            } else {
                l2cu_send_peer_disc_rsp(p_lcb, id, lcid, rcid);
            }

            break;

        case L2CAP_CMD_DISC_RSP:
            STREAM_TO_UINT16(p, &rcid);
            STREAM_TO_UINT16(p, &lcid);

            if ((p_ccb = l2cu_find_ccb_by_cid(p_lcb, lcid)) != NULL) {
                if ((p_ccb->remote_cid == rcid) && (p_ccb->local_id == id)) {
                    l2c_csm_execute(p_ccb, L2CEVT_L2CAP_DISCONNECT_RSP, &con_info);
                }
            }

            break;

        case L2CAP_CMD_ECHO_REQ:
            if (cmd_len < btu_cb.hcit_acl_pkt_size - 12) {
                l2cu_send_peer_echo_rsp(p_lcb, id, p, cmd_len);
            } else {
                l2cu_send_peer_echo_rsp(p_lcb, id, NULL, 0);
            }

            break;

        case L2CAP_CMD_ECHO_RSP:
            if (p_lcb->p_echo_rsp_cb) {
                tL2CA_ECHO_RSP_CB *p_cb = p_lcb->p_echo_rsp_cb;

                p_lcb->p_echo_rsp_cb = NULL;

                (*p_cb)(L2CAP_PING_RESULT_OK);
            }
            break;

        case L2CAP_CMD_INFO_REQ:
            STREAM_TO_UINT16(p, &info_type);
            l2cu_send_peer_info_rsp(p_lcb, id, info_type);
            break;

        case L2CAP_CMD_INFO_RSP:
            break;

        default:
            L2CAP_WARNING1("L2CAP - bad cmd code: %d", cmd_code);
            l2cu_send_peer_cmd_reject(p_lcb, L2CAP_CMD_REJ_NOT_UNDERSTOOD, id, 0, 0);
            return;
        }
    }
}
