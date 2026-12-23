/* lib/libs/rvl_sdk_bte_sdp_main__801B0534.c: sdp_init. Belongs to lib/libs/rvl_sdk_bte_sdp_main.c, kept apart because its declarations differ from its neighbours'. */
/* 801B0534 size 0x1A0 proven: string */
#include "wb/libs.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -ipa file -use_lmw_stmw off */
#pragma readonly_strings on
typedef struct tL2CAP_CFG_INFO { /* size 0x3C */
    /* 0x00 */ u16 result;
    /* 0x02 */ u8 mtu_present;
    /* 0x04 */ u16 mtu;
    /* 0x06 */ u8 qos_present;
    /* 0x08 */ u32 qos[6];
    /* 0x20 */ u8 flush_to_present;
    /* 0x22 */ u16 flush_to;
    /* 0x24 */ u8 unk24[0x18];
} tL2CAP_CFG_INFO;
typedef struct tL2CAP_APPL_INFO { /* size 0x28 */
    /* 0x00 */ void (*pL2CA_ConnectInd_Cb)(u8 *bda, u16 lcid, u16 psm, u8 id);
    /* 0x04 */ void (*pL2CA_ConnectCfm_Cb)(u16 lcid, u16 result);
    /* 0x08 */ void (*pL2CA_ConnectPnd_Cb)(u16 lcid);
    /* 0x0C */ void (*pL2CA_ConfigInd_Cb)(u16 lcid, tL2CAP_CFG_INFO *cfg);
    /* 0x10 */ void (*pL2CA_ConfigCfm_Cb)(u16 lcid, tL2CAP_CFG_INFO *cfg);
    /* 0x14 */ void (*pL2CA_DisconnectInd_Cb)(u16 lcid, u8 needsAck);
    /* 0x18 */ void (*pL2CA_DisconnectCfm_Cb)(u16 lcid, u16 result);
    /* 0x1C */ void (*pL2CA_QoSViolationInd_Cb)(u8 *bda);
    /* 0x20 */ void (*pL2CA_DataInd_Cb)(u16 lcid, void *buf);
    /* 0x24 */ void (*pL2CA_CongestionStatus_Cb)(u16 lcid, u8 congested);
} tL2CAP_APPL_INFO;
typedef struct tSDP_CB { /* size 0x4634 */
    /* 0x0000 */ tL2CAP_CFG_INFO l2cap_my_cfg;
    /* 0x003C */ u8 unk003C[0x45C8];
    /* 0x4604 */ tL2CAP_APPL_INFO reg_info;
    /* 0x462C */ u16 max_attr_list_size;
    /* 0x462E */ u16 max_recs_per_search;
    /* 0x4630 */ u8 trace_level;
} tSDP_CB;
extern tSDP_CB sdp_cb;
void *memset(void *dst, int value, unsigned long size);
void LogMsg_0(u32 type, const char *text);
u8 BTM_SetSecurityLevel(u8 is_originator, const char *p_name, u8 service_id, u16 sec_level, u16 psm, u32 mx_proto_id, u32 mx_chan_id);
u8 L2CA_Register(u16 psm, tL2CAP_APPL_INFO *p_cb_info);
void sdp_connect_ind(u8 *bda, u16 lcid, u16 psm, u8 id);
void sdp_connect_cfm(u16 lcid, u16 result);
void sdp_config_ind(u16 lcid, tL2CAP_CFG_INFO *cfg);
void sdp_config_cfm(u16 lcid, tL2CAP_CFG_INFO *cfg);
void sdp_disconnect_ind(u16 lcid, u8 needsAck);
void sdp_disconnect_cfm(u16 lcid, u16 result);
void sdp_data_ind(u16 lcid, void *buf);

#define SDP_SERVICE_NAME "Service Discovery"
#define MSG_NO_SERVER_SECURITY "Security Registration Server failed"
#define MSG_NO_CLIENT_SECURITY "Security Registration for Client failed"
#define MSG_NO_REGISTRATION "SDP Registration failed"
#define SDP_PSM 1
#define BT_TRACE_LEVEL_NONE 0
#define BT_TRACE_LEVEL_ERROR 1
#define SDP_TRACE_ERROR(text)                          \
    if (sdp_cb.trace_level >= BT_TRACE_LEVEL_ERROR) {  \
        LogMsg_0(0xA0000, text);                       \
    }

/* Starts the Bluetooth service list (SDP), with which devices ask each other what they can do. */
void sdp_init(void) {
    memset(&sdp_cb, 0, sizeof(sdp_cb));
    /* settings for each connection: packets of up to 256 bytes that never get too old */
    sdp_cb.l2cap_my_cfg.mtu_present = 1;
    sdp_cb.l2cap_my_cfg.mtu = 256;
    sdp_cb.l2cap_my_cfg.flush_to_present = 1;
    sdp_cb.l2cap_my_cfg.flush_to = 0xFFFF;
    sdp_cb.max_attr_list_size = 256 - 16;
    sdp_cb.max_recs_per_search = 21;
    /* no security is needed, neither for incoming nor for outgoing connections */
    if (!BTM_SetSecurityLevel(0, SDP_SERVICE_NAME, 0, 0, SDP_PSM, 0, 0)) {
        SDP_TRACE_ERROR(MSG_NO_SERVER_SECURITY);
        return;
    }
    if (!BTM_SetSecurityLevel(1, SDP_SERVICE_NAME, 0, 0, SDP_PSM, 0, 0)) {
        SDP_TRACE_ERROR(MSG_NO_CLIENT_SECURITY);
        return;
    }
    sdp_cb.trace_level = BT_TRACE_LEVEL_NONE;
    /* functions for the events of the connection */
    sdp_cb.reg_info.pL2CA_ConnectInd_Cb = sdp_connect_ind;
    sdp_cb.reg_info.pL2CA_ConnectCfm_Cb = sdp_connect_cfm;
    sdp_cb.reg_info.pL2CA_ConnectPnd_Cb = NULL;
    sdp_cb.reg_info.pL2CA_ConfigInd_Cb = sdp_config_ind;
    sdp_cb.reg_info.pL2CA_ConfigCfm_Cb = sdp_config_cfm;
    sdp_cb.reg_info.pL2CA_DisconnectInd_Cb = sdp_disconnect_ind;
    sdp_cb.reg_info.pL2CA_DisconnectCfm_Cb = sdp_disconnect_cfm;
    sdp_cb.reg_info.pL2CA_QoSViolationInd_Cb = NULL;
    sdp_cb.reg_info.pL2CA_DataInd_Cb = sdp_data_ind;
    sdp_cb.reg_info.pL2CA_CongestionStatus_Cb = NULL;
    if (!L2CA_Register(SDP_PSM, &sdp_cb.reg_info)) {
        SDP_TRACE_ERROR(MSG_NO_REGISTRATION);
    }
}
