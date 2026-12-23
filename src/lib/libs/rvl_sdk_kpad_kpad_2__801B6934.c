/* lib/libs/rvl_sdk_kpad_kpad_2__801B6934.c: KPADInitEx. Belongs to lib/libs/rvl_sdk_kpad_kpad_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801B6934 size 0x2F4 likely: registers KPAD version string, resets 4 channels */
#include "wb/libs.h"

void WPADControlMotor(s32 arg0, s32 arg1);
/* wb-flags: -ipa file -fp_contract off -inline auto */
/* RVL_SDK KPAD, release build of Aug 8 2007; the same source as libs/petari/src/RVL_SDK/kpad/KPAD.c */
typedef s32 BOOL;

#define KPAD_BTN_NO_RPT_DELAY 40000
#define KPAD_DPD_RESO_WX WPAD_DPD_IMG_RESO_WX
#define KPAD_DPD_RESO_WY WPAD_DPD_IMG_RESO_WY
#define WPAD_MAX_CONTROLLERS 4
#define WPAD_MOTOR_STOP 0
#define WPAD_DPD_IMG_RESO_WX 1024
#define WPAD_DPD_IMG_RESO_WY 768
#define WPAD_DEV_NOT_FOUND 253
#define WPAD_FMT_CORE 0
#define WPAD_STATE_SETUP 3
#define WPAD_ERR_NO_CONTROLLER -1
#define WPADStopMotor(chan) WPADControlMotor((chan), WPAD_MOTOR_STOP)
#define KPAD_RING_SIZE 16
#define MTXDegToRad(a) ((a) * 0.01745329252f)
#define TRUE 1

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef f32 Mtx[3][4];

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

extern f32 lbl_803B1D20;
extern f32 lbl_803B1D38;
extern f32 lbl_803B1D74;
extern f32 lbl_803B1D0C;
extern Vec2 lbl_803B1D10;
extern Vec2 lbl_803B1D18;
extern Vec2 lbl_803B27C0;
extern f32 lbl_803B27D8;
extern f32 lbl_803B27DC;
extern const char *lbl_803B1D08;
extern Mtx lbl_8030ACF8;
#define kp_obj_interval lbl_803B1D20
#define kp_err_dist_max lbl_803B1D38
#define kp_fs_revise_deg lbl_803B1D74
#define idist_org lbl_803B1D0C
#define iaccXY_nrm_hori lbl_803B1D10
#define isec_nrm_hori lbl_803B1D18
#define icenter_org lbl_803B27C0
#define kp_dist_vv1 lbl_803B27D8
#define kp_err_dist_min lbl_803B27DC
#define __KPADVersion lbl_803B1D08
#define kp_fs_rot lbl_8030ACF8

extern KPADInsideStatus inside_kpads[WPAD_MAX_CONTROLLERS];
double sqrt(double);
double sin(double);
double cos(double);
void *memset(void *dst, int value, u32 size);
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void OSRegisterVersion(const char *version);
void WPADInit(void);
s32 WPADGetStatus(void);
u8 WPADGetDpdSensitivity(void);

static void KPADSetBtnRepeat(s32 chan, f32 delay_sec, f32 pulse_sec) {
    KPADInsideStatus* kp = &inside_kpads[chan];
    if (pulse_sec) {
        kp->btn_repeat_delay = (u16)(s32)(delay_sec * 200.0f + 0.5f);
        kp->btn_repeat_pulse = (u16)(s32)(pulse_sec * 200.0f + 0.5f);
    } else {
        kp->btn_repeat_delay = KPAD_BTN_NO_RPT_DELAY;
        kp->btn_repeat_pulse = 0;
    }

    kp->btn_repeat_time = 0;
    kp->btn_repeat_next = kp->btn_repeat_delay;
    kp->btn_cl_repeat_time = 0;
    kp->btn_cl_repeat_next = kp->btn_repeat_delay;
}

static void KPADEnableAimingMode(s32 chan) {
    inside_kpads[chan].aimReq = TRUE;
    inside_kpads[chan].aimEnabled = TRUE;
}

static void KPADSetObjInterval(f32 interval) {
    BOOL enabled = OSDisableInterrupts();
    kp_obj_interval = interval;
    kp_err_dist_min = interval / 0.383864f;
    kp_dist_vv1 = interval / 0.383864f;
    OSRestoreInterrupts(enabled);
}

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

static void KPADReset(void) {
    s32 chan;
    KPADSetObjInterval(kp_obj_interval);

    chan = WPAD_MAX_CONTROLLERS - 1;
    do {
        if (WPADGetStatus() == WPAD_STATE_SETUP) {
            WPADStopMotor(chan);
        }
        inside_kpads[chan].resetReq = TRUE;
    } while (--chan >= 0);
}

/* Starts the controller library with memory for all controllers and sets the standard values: pointer facing
 * the screen, no smoothing, no button repeat. */
void KPADInitEx(void) {
    s32 i;
    KPADInsideStatus* kp;
    u32 idx;

    WPADInit();
    memset(&inside_kpads, 0, sizeof(inside_kpads));
    /* largest distance at which the pointer is accepted */
    kp_err_dist_max = (f32)(1.0f + (f32)WPADGetDpdSensitivity());

    i = 0;
    do {
        kp = &inside_kpads[i];
        kp->dpdEnabled = TRUE;
        kp->dpdCmd = 0;
        kp->status.dev_type = WPAD_DEV_NOT_FOUND;
        kp->status.data_format = WPAD_FMT_CORE;
        /* start values for the place of the player */
        kp->dist_org = idist_org;
        kp->accXY_nrm_hori = iaccXY_nrm_hori;
        kp->sec_nrm_hori = isec_nrm_hori;
        kp->center_org = icenter_org;
        calc_dpd2pos_scale(kp);
        /* a radius of 0 and a sensitivity of 1 mean: use every value as it is */
        kp->pos_play_radius = kp->hori_play_radius = kp->dist_play_radius = kp->acc_play_radius = 0.0f;
        kp->pos_sensitivity = kp->hori_sensitivity = kp->dist_sensitivity = kp->acc_sensitivity = 1.0f;
        kp->pos_play_mode = kp->hori_play_mode = kp->dist_play_mode = kp->acc_play_mode = KPAD_PLAY_MODE_LOOSE;

        KPADSetBtnRepeat(i, 0.0f, 0.0f);
        KPADEnableAimingMode(i);
        kp->fsAccRevise = 0;

        /* rotation around x that corrects the sensor of the Nunchuk */
        kp_fs_rot[0][0] = 1;
        kp_fs_rot[0][1] = 0;
        kp_fs_rot[0][2] = 0;
        kp_fs_rot[0][3] = 0;
        kp_fs_rot[1][0] = 0;
        kp_fs_rot[1][1] = (f32)cos(MTXDegToRad(kp_fs_revise_deg));
        kp_fs_rot[1][2] = (f32)-sin(MTXDegToRad(kp_fs_revise_deg));
        kp_fs_rot[1][3] = 0;
        kp_fs_rot[2][0] = 0;
        kp_fs_rot[2][1] = (f32)sin(MTXDegToRad(kp_fs_revise_deg));
        kp_fs_rot[2][2] = (f32)cos(MTXDegToRad(kp_fs_revise_deg));
        kp_fs_rot[2][3] = 0;

        idx = 0;
        do {
            /* the ring buffer holds no valid sample yet */
            kp->uniRingBuf[idx].u.core.err = WPAD_ERR_NO_CONTROLLER;
        } while (++idx < KPAD_RING_SIZE);

    } while (++i < WPAD_MAX_CONTROLLERS);

    KPADReset();
    OSRegisterVersion(__KPADVersion);
}
