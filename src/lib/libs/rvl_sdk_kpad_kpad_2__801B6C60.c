/* lib/libs/rvl_sdk_kpad_kpad_2__801B6C60.c: KPADiSamplingCallback. Belongs to lib/libs/rvl_sdk_kpad_kpad_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801B6C60 size 0x2D8 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -ipa file -fp_contract off -inline auto */
/* RVL_SDK KPAD, release build of Aug 8 2007; the same source as libs/petari/src/RVL_SDK/kpad/KPAD.c */
typedef s32 BOOL;

#define KPAD_DPD_RESO_WX WPAD_DPD_IMG_RESO_WX
#define KPAD_DPD_RESO_WY WPAD_DPD_IMG_RESO_WY
#define WPAD_MAX_CONTROLLERS 4
#define WPAD_DPD_IMG_RESO_WX 1024
#define WPAD_DPD_IMG_RESO_WY 768
#define WPAD_DEV_CORE 0
#define WPAD_DEV_FREESTYLE 1
#define WPAD_DEV_CLASSIC 2
#define WPAD_DEV_FUTURE 251
#define WPAD_DEV_NOT_SUPPORTED 252
#define WPAD_DEV_UNKNOWN 255
#define WPAD_FMT_CORE_ACC 1
#define WPAD_FMT_CORE_ACC_DPD 2
#define WPAD_FMT_FREESTYLE_ACC 4
#define WPAD_FMT_FREESTYLE_ACC_DPD 5
#define WPAD_FMT_CLASSIC_ACC 7
#define WPAD_FMT_CLASSIC_ACC_DPD 8
#define WPAD_SENSOR_BAR_POS_TOP 1
#define WPAD_ERR_NONE 0
#define WPAD_ERR_NO_CONTROLLER -1
#define KPAD_RING_SIZE 16
#define FALSE 0
#define TRUE 1

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct DPDObject {
    s16 x;
    s16 y;
    u16 size;
    u8 traceId;
} DPDObject;

typedef struct WPADStatus {
    u16 button;
    s16 accX;
    s16 accY;
    s16 accZ;
    DPDObject obj[4];
    u8 dev;
    s8 err;
} WPADStatus;

typedef struct WPADFSStatus {
    u16 button;
    s16 accX;
    s16 accY;
    s16 accZ;
    DPDObject obj[4];
    u8 dev;
    s8 err;
    s16 fsAccX;
    s16 fsAccY;
    s16 fsAccZ;
    s8 fsStickX;
    s8 fsStickY;
} WPADFSStatus;

typedef struct WPADCLStatus {
    u16 button;
    s16 accX;
    s16 accY;
    s16 accZ;
    DPDObject obj[4];
    u8 dev;
    s8 err;
    u16 clButton;
    s16 clLStickX;
    s16 clLStickY;
    s16 clRStickX;
    s16 clRStickY;
    u8 clTriggerL;
    u8 clTriggerR;
} WPADCLStatus;

typedef void (*WPADCallback)(s32 chan, s32 result);

typedef void (*WPADSamplingCallback)(s32 chan);

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

typedef enum KPADPlayMode { KPAD_PLAY_MODE_LOOSE = 0, KPAD_PLAY_MODE_TIGHT } KPADPlayMode;

typedef union KPADEXStatus {
    struct {
        Vec2 stick;
        Vec acc;
        f32 acc_value;
        f32 acc_speed;
    } fs;

    struct {
        u32 hold;
        u32 trig;
        u32 release;
        Vec2 lstick;
        Vec2 rstick;
        f32 ltrigger;
        f32 rtrigger;
    } cl;
} KPADEXStatus;

typedef struct KPADStatus {
    /* 0x00 */ u32 hold;
    /* 0x04 */ u32 trig;
    /* 0x08 */ u32 release;
    /* 0x0C */ Vec acc;
    /* 0x18 */ f32 acc_value;
    /* 0x1C */ f32 acc_speed;
    /* 0x20 */ Vec2 pos;
    /* 0x28 */ Vec2 vec;
    /* 0x30 */ f32 speed;
    /* 0x34 */ Vec2 horizon;
    /* 0x3C */ Vec2 hori_vec;
    /* 0x44 */ f32 hori_speed;
    /* 0x48 */ f32 dist;
    /* 0x4C */ f32 dist_vec;
    /* 0x50 */ f32 dist_speed;
    /* 0x54 */ Vec2 acc_vertical;
    /* 0x5C */ u8 dev_type;
    /* 0x5D */ s8 wpad_err;
    /* 0x5E */ s8 dpd_valid_fg;
    /* 0x5F */ u8 data_format;
    /* 0x60 */ KPADEXStatus ex_status;
} KPADStatus;

typedef struct KPADUnifiedWpadStatus {
    union {
        WPADStatus core;
        WPADFSStatus fs;
        WPADCLStatus cl;
    } u;
    u8 fmt;
    u8 padding;
} KPADUnifiedWpadStatus;

typedef struct {
    Vec2 center;
    s8 error_fg;
    s8 state_fg;
    s8 _fg_1;
    s8 _fg_2;
} KPADObj;

typedef void (*KPADControlDpdCallback)(s32 chan, s32 reason);

typedef struct {
    KPADStatus status;

    f32 pos_play_radius;
    f32 pos_sensitivity;

    f32 hori_play_radius;
    f32 hori_sensitivity;

    f32 dist_play_radius;
    f32 dist_sensitivity;

    f32 acc_play_radius;
    f32 acc_sensitivity;
    f32 dist_org;
    Vec2 accXY_nrm_hori;
    Vec2 sec_nrm_hori;
    Vec2 center_org;
    f32 dpd2pos_scale;
    KPADObj kobj_sample[4];
    KPADObj kobj_regular[2];
    s16 valid_objs;
    u8 bufIdx;
    u8 bufCount;
    KPADUnifiedWpadStatus uniRingBuf[KPAD_RING_SIZE];
    f32 sec_length;
    Vec2 sec_nrm;
    f32 sec_dist;
    f32 trust_sec_length;
    Vec hard_acc;
    Vec2 obj_horizon;
    Vec2 acc_horizon;
    Vec2 ah_circle_pos;
    u16 ah_circle_ct;
    u8 dpd_valid2_ct;
    s8 _fg_4;
    u16 btn_repeat_time;
    u16 btn_repeat_next;
    u16 btn_repeat_delay;
    u16 btn_repeat_pulse;
    u16 btn_cl_repeat_time;
    u16 btn_cl_repeat_next;
    KPADControlDpdCallback dpd_ctrl_callback;
    f32 acc_scale_x;
    f32 acc_scale_y;
    f32 acc_scale_z;
    f32 fs_acc_scale_x;
    f32 fs_acc_scale_y;
    f32 fs_acc_scale_z;
    Vec2 kobj_frame_min;
    Vec2 kobj_frame_max;
    f32 err_dist_speed_1;
    f32 err_dist_speedM_1;
    f32 ah_circle_radius2;
    f32 dist_vv1;
    f32 err_dist_min;
    WPADSamplingCallback appSamplingCallback;
    u8 readLocked;
    u8 resetReq;
    u8 exResetReq;
    u8 dpdIssued;
    u8 dpdEnabled;
    u8 dpdCmd;
    u8 dpdPreCallbackDone;
    u8 dpdPostCallbackDone;
    u8 aimReq;
    u8 aimEnabled;
    u8 fsAccRevise;
    u8 padding;
    KPADPlayMode pos_play_mode;
    KPADPlayMode hori_play_mode;
    KPADPlayMode dist_play_mode;
    KPADPlayMode acc_play_mode;

} KPADInsideStatus;

extern KPADInsideStatus inside_kpads[WPAD_MAX_CONTROLLERS];
double sqrt(double);
s32 WPADProbe(s32 chan, u32 *type);
void WPADRead(s32 chan, void *status);
u32 WPADGetDataFormat(s32 chan);
s32 WPADSetDataFormat(s32 chan, u32 format);
BOOL WPADIsDpdEnabled(s32 chan);
s32 WPADControlDpd(s32 chan, u32 command, WPADCallback callback);
u8 WPADGetSensorBarPosition(void);   /* WPADGetSensorBarPosition */
void KPADiControlDpdCallback(s32 chan, s32 result);

static void calc_dpd2pos_scale(KPADInsideStatus* kp) {
    f32 scale;
    f32 sx, sy;
    sx = 1.0f;
    sy = (f32)KPAD_DPD_RESO_WY / (f32)KPAD_DPD_RESO_WX;

    scale = sqrt(sx * sx + sy * sy);

    if (kp->center_org.x < 0.0f) {
        sx += kp->center_org.x;
    } else {
        sx -= kp->center_org.x;
    }

    if (kp->center_org.y < 0.0f) {
        sy += kp->center_org.y;
    } else {
        sy -= kp->center_org.y;
    }

    kp->dpd2pos_scale = scale / ((sx < sy) ? sx : sy);
}

static void KPADSetSensorHeight(s32 chan, f32 level) {
    KPADInsideStatus* kp = &inside_kpads[chan];

    kp->center_org.x = 0.0f;
    kp->center_org.y = -level;
    calc_dpd2pos_scale(kp);
}

/* Called for every new sample of a Wii Remote. Stores the raw sample in the ring buffer of the controller,
 * applies a pending change of the aiming mode, and switches the camera mode or the data format when they do not
 * fit the attached extension and the pointer option. */
void KPADiSamplingCallback(s32 chan) {
    KPADInsideStatus* kp = &inside_kpads[chan];
    KPADUnifiedWpadStatus* uwp;
    u32 idx;
    u32 type;
    u32 curDpd;
    f32 aimClbr;
    static struct {
        u8 dpd;
        u8 fmt;
    /* camera mode and data format; two entries for each kind of device: without and with pointer */
    } table[] = {{0, WPAD_FMT_CORE_ACC},          {3, WPAD_FMT_CORE_ACC_DPD}, {0, WPAD_FMT_FREESTYLE_ACC},
                 {1, WPAD_FMT_FREESTYLE_ACC_DPD}, {0, WPAD_FMT_CLASSIC_ACC},  {1, WPAD_FMT_CLASSIC_ACC_DPD}};

    /* nothing to store when no controller is connected */
    if (WPADProbe(chan, &type) == WPAD_ERR_NO_CONTROLLER) {
        goto finish;
    }

    /* copy the sample into the next slot of the ring */
    idx = kp->bufIdx;
    if (idx >= KPAD_RING_SIZE) {
        idx = 0;
    }

    uwp = &kp->uniRingBuf[idx];
    WPADRead(chan, &uwp->u);
    uwp->fmt = (u8)WPADGetDataFormat(chan);

    kp->bufIdx = (u8)(idx + 1);
    if (kp->bufCount < KPAD_RING_SIZE) {
        kp->bufCount++;
    }

    /* a new aiming mode was asked for: set the height of the sensor bar, above or below the screen */
    if (kp->aimReq) {
        if (kp->aimEnabled) {
            if (WPAD_SENSOR_BAR_POS_TOP == WPADGetSensorBarPosition()) {
                aimClbr = 0.2f;
            } else {
                aimClbr = -0.2f;
            }
        } else {
            aimClbr = 0.0f;
        }
        KPADSetSensorHeight(chan, aimClbr);

        kp->aimReq = FALSE;
    }

    /* choose the pair of table entries for the attached extension */
    switch (type) {
    case WPAD_DEV_CORE:
    case WPAD_DEV_FUTURE:
    case WPAD_DEV_NOT_SUPPORTED:
    case WPAD_DEV_UNKNOWN:
        idx = 0;
        break;

    case WPAD_DEV_FREESTYLE:
        idx = 2;
        break;

    case WPAD_DEV_CLASSIC:
        idx = 4;
        break;

    default:
        goto finish;
    }

    /* the second entry of a pair is the one with the pointer */
    if (kp->dpdEnabled) {
        idx += 1;
    }

    curDpd = (u32)(WPADIsDpdEnabled(chan) ? kp->dpdCmd : 0);

    /* wrong camera mode: tell the program (0 = before the change), then order the change once */
    if (curDpd != table[idx].dpd) {
        if (kp->dpd_ctrl_callback && !kp->dpdPreCallbackDone) {
            kp->dpdPreCallbackDone = TRUE;
            kp->dpd_ctrl_callback(chan, 0);
            kp->dpdPostCallbackDone = FALSE;
        }
        if (!kp->dpdIssued) {
            kp->dpdIssued = TRUE;
            if (WPADControlDpd(chan, table[idx].dpd, KPADiControlDpdCallback) == WPAD_ERR_NONE) {
                kp->dpdCmd = table[idx].dpd;
            }
        }
    } else {
        /* the camera is right, so only the data format may need a change */
        if (uwp->fmt != table[idx].fmt) {
            WPADSetDataFormat(chan, table[idx].fmt);
        }
    }

finish:
    /* at last call the function of the program, also when there was no controller */
    if (kp->appSamplingCallback) {
        kp->appSamplingCallback(chan);
    }
}
