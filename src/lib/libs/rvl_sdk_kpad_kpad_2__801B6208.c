/* lib/libs/rvl_sdk_kpad_kpad_2__801B6208.c: KPADiRead. Belongs to lib/libs/rvl_sdk_kpad_kpad_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801B6208 size 0x72C likely: main read loop over sample ring */
#include "wb/libs.h"

/* wb-flags: -ipa file -fp_contract off -inline auto */
/* RVL_SDK KPAD, release build of Aug 8 2007; the same source as libs/petari/src/RVL_SDK/kpad/KPAD.c */
typedef s32 BOOL;

#define KPAD_BUTTON_MASK 0x0000ffff
#define WPAD_MAX_CONTROLLERS 4
#define WPAD_BUTTON_Z 0x2000
#define WPAD_BUTTON_C 0x4000
#define WPAD_DEV_CORE 0
#define WPAD_DEV_FREESTYLE 1
#define WPAD_DEV_CLASSIC 2
#define WPAD_DEV_NOT_FOUND 253
#define WPAD_STATE_SETUP 3
#define WPAD_ERR_NONE 0
#define WPAD_ERR_NO_CONTROLLER -1
#define WPAD_ERR_BUSY -2
#define WPAD_ERR_CORRUPTED -7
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

typedef struct WPADAcc {
    s16 x;
    s16 y;
    s16 z;
} WPADAcc;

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

typedef union {
    KPADStatus k;
    KPADUnifiedWpadStatus w;
} KPADTmpStatus;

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
void *memcpy(void *dst, const void *src, u32 size);
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
s32 WPADGetStatus(void);
s32 WPADProbe(s32 chan, u32 *type);
WPADSamplingCallback WPADSetSamplingCallback(s32 chan, WPADSamplingCallback callback);
void WPADGetAccGravityUnit(s32 chan, u32 type, WPADAcc *acc);
void reset_kpad(KPADInsideStatus* kp);
void KPADiSamplingCallback(s32 chan);
void read_kpad_stick(KPADInsideStatus* kp, KPADUnifiedWpadStatus* uwp);
void read_kpad_acc(KPADInsideStatus* kp, KPADUnifiedWpadStatus* uwp);
void read_kpad_dpd(KPADInsideStatus* kp, KPADUnifiedWpadStatus* uwp);
void calc_button_repeat(KPADInsideStatus* kp, u32 dev_type, u32 count);

static void read_kpad_button(KPADInsideStatus* kp, u32 dev_type, u32 count, u32 core, u32 fs, u32 cl) {
    KPADStatus* sp = &kp->status;
    KPADEXStatus* ep = &kp->status.ex_status;
    u32 old_fg, change_fg;
    u32 cl_old_fg, cl_change_fg;
    old_fg = sp->hold & KPAD_BUTTON_MASK;
    sp->hold = (core & (KPAD_BUTTON_MASK & ~(WPAD_BUTTON_Z | WPAD_BUTTON_C))) | (fs & (WPAD_BUTTON_Z | WPAD_BUTTON_C));
    change_fg = sp->hold ^ old_fg;
    sp->trig = change_fg & sp->hold;
    sp->release = change_fg & old_fg;

    if (dev_type == WPAD_DEV_CLASSIC) {
        cl_old_fg = ep->cl.hold & KPAD_BUTTON_MASK;
        ep->cl.hold = cl & KPAD_BUTTON_MASK;
        cl_change_fg = ep->cl.hold ^ cl_old_fg;
        ep->cl.trig = cl_change_fg & ep->cl.hold;
        ep->cl.release = cl_change_fg & cl_old_fg;
    }

    calc_button_repeat(kp, dev_type, count);
}

static void KPADiControlDpdCallback(s32 chan, s32 result) {
    KPADInsideStatus* kp = &inside_kpads[chan];

    if (result == WPAD_ERR_NONE) {
        if (kp->dpd_ctrl_callback && !kp->dpdPostCallbackDone) {
            kp->dpdPostCallbackDone = TRUE;
            kp->dpd_ctrl_callback(chan, 1);
            kp->dpdPreCallbackDone = FALSE;
        }
    }
    kp->dpdIssued = FALSE;
}


/* Reads the waiting samples of a controller and turns them into finished states: buttons, sticks, acceleration
 * and pointer. The newest one is samplingBufs[0]. Returns the number of states, at most length. */
s32 KPADiRead(s32 chan, KPADStatus samplingBufs[], u32 length) {
    KPADTmpStatus* tp = (KPADTmpStatus*)samplingBufs;
    KPADUnifiedWpadStatus uwStatus;
    KPADInsideStatus* kp = &inside_kpads[chan];
    KPADUnifiedWpadStatus* uwp;
    s32 wpad_err;
    s32 idx;
    u32 copy_ct;
    u32 return_ct = 0;
    u32 bufCount;
    BOOL enabled;
    u32 lastCoreButton;
    u32 lastFsButton;
    u32 lastClButton;
    u32 lastDev;

    if (WPADGetStatus() != WPAD_STATE_SETUP) {
        return 0;
    }

    enabled = OSDisableInterrupts();
    /* another call is still working on this controller */
    if (kp->readLocked) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    kp->readLocked = TRUE;

    wpad_err = WPADProbe(chan, NULL);
    /* the controller is gone while its camera was being switched: finish that */
    if (wpad_err == WPAD_ERR_NO_CONTROLLER && kp->dpd_ctrl_callback && kp->dpdPreCallbackDone && !kp->dpdPostCallbackDone) {
        KPADiControlDpdCallback(chan, WPAD_ERR_NONE);
    }

    OSRestoreInterrupts(enabled);

    /* a reset was asked for */
    if (kp->resetReq) {
        kp->status.wpad_err = (s8)wpad_err;
        reset_kpad(kp);
    }

    WPADSetSamplingCallback(chan, KPADiSamplingCallback);

    if (kp->bufCount && samplingBufs && length) {
        enabled = OSDisableInterrupts();

        /* take the newest samples out of the ring buffer; the raw data waits in the memory for the results */
        bufCount = kp->bufCount;
        if (bufCount > length) {
            copy_ct = length;
        } else {
            copy_ct = bufCount;
        }
        kp->bufCount = 0;
        return_ct = copy_ct;

        tp += copy_ct;

        idx = (s32)(kp->bufIdx - copy_ct);
        if (idx < 0) {
            idx += KPAD_RING_SIZE;
        }

        --tp;
        while (--copy_ct) {
            --tp;
            tp->w = kp->uniRingBuf[idx];
            idx++;
            if (idx >= KPAD_RING_SIZE) {
                idx = 0;
            }
        }
        /* the newest sample is kept apart: the raw samples lie one place before their results, so it has no room there */
        uwStatus = kp->uniRingBuf[idx];

        OSRestoreInterrupts(enabled);
        {
            WPADAcc core1G = {1, 1, 1};
            WPADAcc fs1G = {1, 1, 1};

            /* raw acceleration at 1 g; without it use 100, and 200 for the Nunchuk */
            WPADGetAccGravityUnit(chan, WPAD_DEV_CORE, &core1G);
            if (core1G.x * core1G.y * core1G.z != 0) {
                kp->acc_scale_x = 1.0f / core1G.x;
                kp->acc_scale_y = 1.0f / core1G.y;
                kp->acc_scale_z = 1.0f / core1G.z;
            } else {
                kp->acc_scale_x = 1.0f / 100;
                kp->acc_scale_y = 1.0f / 100;
                kp->acc_scale_z = 1.0f / 100;
            }

            WPADGetAccGravityUnit(chan, WPAD_DEV_FREESTYLE, &fs1G);
            if (fs1G.x * fs1G.y * fs1G.z != 0) {
                kp->fs_acc_scale_x = 1.0f / fs1G.x;
                kp->fs_acc_scale_y = 1.0f / fs1G.y;
                kp->fs_acc_scale_z = 1.0f / fs1G.z;
            } else {
                kp->fs_acc_scale_x = 1.0f / 200;
                kp->fs_acc_scale_y = 1.0f / 200;
                kp->fs_acc_scale_z = 1.0f / 200;
            }
        }

        copy_ct = return_ct;
        /* find the newest good button state; the mask means "none yet" */
        lastCoreButton = lastFsButton = lastClButton = KPAD_BUTTON_MASK;
        lastDev = WPAD_DEV_NOT_FOUND;
        tp = (KPADTmpStatus*)samplingBufs + copy_ct;
        --tp;
        do {
            --tp;
            uwp = (copy_ct > 1) ? &tp->w : &uwStatus;
            switch (uwp->u.core.err) {
            case WPAD_ERR_NONE:
                lastDev = uwp->u.core.dev;
                if (lastDev == WPAD_DEV_FREESTYLE) {
                    lastFsButton = uwp->u.fs.button;
                    lastClButton = 0;
                } else if (lastDev == WPAD_DEV_CLASSIC) {
                    lastFsButton = 0;
                    lastClButton = uwp->u.cl.clButton;
                } else {
                    lastFsButton = lastClButton = 0;
                }
            case WPAD_ERR_CORRUPTED:
            case WPAD_ERR_BUSY:
                lastCoreButton = uwp->u.core.button;
                break;

            default:
                break;
            }
        } while (--copy_ct);

        /* no good sample: give back the old state */
        if (lastCoreButton == KPAD_BUTTON_MASK) {
            do {
                memcpy(samplingBufs, &kp->status, sizeof(KPADStatus));
                samplingBufs++;
            } while (--return_ct);
            goto finish;
        }
        if (lastFsButton == KPAD_BUTTON_MASK) {
            lastFsButton = kp->status.hold;
        }
        if (lastClButton == KPAD_BUTTON_MASK) {
            lastClButton = kp->status.ex_status.cl.hold;
        }
        /* buttons are worked out once for all samples together */
        read_kpad_button(kp, lastDev, bufCount, lastCoreButton, lastFsButton, lastClButton);

        copy_ct = return_ct;
        tp = (KPADTmpStatus*)samplingBufs + copy_ct;
        --tp;

        do {
            --tp;
            uwp = (copy_ct > 1) ? &tp->w : &uwStatus;

            kp->status.wpad_err = uwp->u.core.err;
            /* something else was plugged in */
            if (kp->status.dev_type != uwp->u.core.dev) {
                if (uwp->u.core.err == WPAD_ERR_NONE || uwp->u.core.err == WPAD_ERR_BUSY || uwp->u.core.err == WPAD_ERR_NO_CONTROLLER) {
                    kp->status.dev_type = uwp->u.core.dev;
                    kp->exResetReq = TRUE;
                }
            }
            /* now the other parts, from the oldest sample to the newest */
            kp->status.data_format = uwp->fmt;

            switch (uwp->u.core.err) {
            case WPAD_ERR_NONE:
                read_kpad_stick(kp, uwp);
            case WPAD_ERR_CORRUPTED:
                read_kpad_acc(kp, uwp);
                read_kpad_dpd(kp, uwp);
                break;

            default:
                kp->status.dpd_valid_fg = FALSE;
                break;
            }
            tp[1].k = kp->status;

        } while (--copy_ct);
    }

finish:
    kp->readLocked = FALSE;
    return (s32)return_ct;
}
