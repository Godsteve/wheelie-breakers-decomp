/* lib/libs/rvl_sdk_bte_btm_inq__801933B4.c: BTM_StartInquiry. Belongs to lib/libs/rvl_sdk_bte_btm_inq.c, kept apart because its declarations differ from its neighbours'. */
/* 801933B4 size 0x1B4 proven: string */
#include "wb/libs.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -ipa file */
typedef struct tBTM_INQ_PARMS { /* size 0xA */
    /* 0x0 */ u8 mode;
    /* 0x1 */ u8 duration;
    /* 0x2 */ u8 max_resps;
    /* 0x3 */ u8 filter_cond_type;
    /* 0x4 */ u8 filter_cond[6];
} tBTM_INQ_PARMS;
typedef struct tBTM_INQUIRY_VAR_ST { /* from 0x16B0 of btm_cb */
    /* 0x000 */ void *p_inq_cmpl_cb;
    /* 0x004 */ void *p_inq_results_cb;
    /* 0x008 */ u8 unk008[0x17C];
    /* 0x184 */ tBTM_INQ_PARMS inqparms;
    /* 0x18E */ u8 inq_cmpl_status;
    /* 0x18F */ u8 inq_cmpl_num_resp;
    /* 0x190 */ u8 unk190[4];
    /* 0x194 */ u8 inqfilt_active;
    /* 0x195 */ u8 unk195[2];
    /* 0x197 */ u8 state;
    /* 0x198 */ u8 inq_active;
} tBTM_INQUIRY_VAR_ST;
typedef struct tBTM_CB {
    /* 0x0000 */ u8 unk0000[0x16B0];
    /* 0x16B0 */ tBTM_INQUIRY_VAR_ST btm_inq_vars;
    /* 0x184C */ u8 unk184C[0xF74];
    /* 0x27C0 */ u8 trace_level;
} tBTM_CB;
extern tBTM_CB btm_cb;
extern const char lbl_802991BC[];               /* "BTM_StartInquiry: mode: %d, dur: %d, rsps: %d, flt: %d" */
void LogMsg_4(u32 type, const char *text, u32 p1, u32 p2, u32 p3, u32 p4);
u8 BTM_IsDeviceUp(void);
u8 btm_set_inq_event_filter(u8 filter_cond_type, void *p_filt_cond);

#define BTM_CMD_STARTED 1
#define BTM_BUSY 2
#define BTM_ILLEGAL_VALUE 5
#define BTM_WRONG_MODE 6
#define BTM_GENERAL_INQUIRY 0
#define BTM_LIMITED_INQUIRY 1
#define BTM_LIMITED_INQUIRY_ACTIVE 1
#define BTM_GENERAL_INQUIRY_ACTIVE 2
#define BTM_CLR_INQUIRY_FILTER 0
#define BTM_FILTER_COND_DEVICE_CLASS 1
#define BTM_FILTER_COND_BD_ADDR 2
#define BTM_INQ_INACTIVE_STATE 0
#define BTM_INQ_CLR_FILT_STATE 1
#define BTM_INQ_SET_FILT_STATE 2
#define BTM_INQ_ACTIVE_STATE 3
#define BT_TRACE_LEVEL_API 3

/* Starts a search for Bluetooth devices nearby. p_results_cb is called for each device found and p_cmpl_cb at
 * the end. The search begins with setting a filter for the kind of devices. */
u8 BTM_StartInquiry(tBTM_INQ_PARMS *p_inqparms, void *p_results_cb, void *p_cmpl_cb) {
    u8 status;
    tBTM_INQUIRY_VAR_ST *p_inq = &btm_cb.btm_inq_vars;

    if (btm_cb.trace_level >= BT_TRACE_LEVEL_API) {
        LogMsg_4(0xD0002, lbl_802991BC, p_inqparms->mode, p_inqparms->duration, p_inqparms->max_resps, p_inqparms->filter_cond_type);
    }
    /* only one search at a time */
    if (p_inq->inq_active != 0 || p_inq->inqfilt_active) {
        return BTM_BUSY;
    }
    if (p_inqparms->mode != BTM_GENERAL_INQUIRY && p_inqparms->mode != BTM_LIMITED_INQUIRY) {
        return BTM_ILLEGAL_VALUE;
    }
    if (!BTM_IsDeviceUp()) {
        return BTM_WRONG_MODE;
    }
    /* keep the settings; the later steps need them */
    p_inq->inqparms = *p_inqparms;
    p_inq->state = BTM_INQ_ACTIVE_STATE;
    p_inq->p_inq_cmpl_cb = p_cmpl_cb;
    p_inq->p_inq_results_cb = p_results_cb;
    p_inq->inq_cmpl_num_resp = 0;
    p_inq->inq_active = p_inqparms->mode == BTM_LIMITED_INQUIRY ? BTM_LIMITED_INQUIRY_ACTIVE : BTM_GENERAL_INQUIRY_ACTIVE;
    switch (p_inqparms->filter_cond_type) {
    /* no filter: remove the old one, then the search can start */
    case BTM_CLR_INQUIRY_FILTER:
        p_inq->state = BTM_INQ_SET_FILT_STATE;
        break;
    /* a filter: remove the old one first, the new one is set in the next step */
    case BTM_FILTER_COND_DEVICE_CLASS:
    case BTM_FILTER_COND_BD_ADDR:
        p_inq->state = BTM_INQ_CLR_FILT_STATE;
        p_inqparms->filter_cond_type = BTM_CLR_INQUIRY_FILTER;
        break;
    default:
        return BTM_ILLEGAL_VALUE;
    }
    if ((status = btm_set_inq_event_filter(p_inqparms->filter_cond_type, p_inqparms->filter_cond)) != BTM_CMD_STARTED) {
        p_inq->state = BTM_INQ_INACTIVE_STATE;
    }
    return status;
}
