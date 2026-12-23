/* The Home Button menu's view of the Wii Remotes: Controller stands for one remote, RemoteSpk plays the
 * menu's sounds through the speakers of all four.
 * The class layouts were compared with the CC0 projects ogws and wii-ipl and checked against the offsets
 * in this game. */
#ifndef WB_HBM_REMOTE_H
#define WB_HBM_REMOTE_H

/* The library counts in long where this project uses int. The two are the same size, but the names of
 * C++ functions contain the difference. */
typedef long hbm_s32;
typedef unsigned long hbm_u32;
#define s32 hbm_s32
#define u32 hbm_u32

typedef s64 OSTime;
struct OSContext;
struct OSAlarm { /* size 0x30 */
    OSTime data[6];
};
typedef void (*OSAlarmHandler)(OSAlarm *alarm, OSContext *context);
typedef void (*WPADCallback)(s32 chan, s32 result);

enum { WPAD_MAX_CONTROLLERS = 4 };

enum {                                      /* results of the remote library */
    WPAD_ERR_OK = 0,
    WPAD_ERR_NO_CONTROLLER = -1,
    WPAD_ERR_BUSY = -2,
    WPAD_ERR_TRANSFER = -3
};

enum {                                      /* commands of WPADControlSpeaker */
    WPAD_SPEAKER_OFF = 0,
    WPAD_SPEAKER_ON = 1,
    WPAD_SPEAKER_MUTE = 2,
    WPAD_SPEAKER_UNMUTE = 3,
    WPAD_SPEAKER_PLAY = 4
};

struct WENCInfo { /* size 0x20, memory of the encoder between two packets */
    u32 state[8];
};
struct ARCHandle { /* size 0x1C */
    u32 data[7];
};

extern "C" {
void OSCancelAlarm(OSAlarm *alarm);
void OSSetAlarm(OSAlarm *alarm, OSTime tick, OSAlarmHandler handler);
void OSSetAlarmUserData(OSAlarm *alarm, void *data);
int WPADIsSpeakerEnabled(s32 chan);
s32 WPADControlSpeaker(s32 chan, u32 command, WPADCallback callback);
}

/* the timer runs at a quarter of the bus clock, whose frequency the system leaves in low memory */
#define TIMER_CLOCK (*(u32 *)0x800000F8 / 4)
#define MILLISECONDS_TO_TICKS(ms) ((ms) * (TIMER_CLOCK / 1000))
#define NANOSECONDS_TO_TICKS(ns) ((ns) * (TIMER_CLOCK / 125000) / 8000)
#define TICKS_TO_MILLISECONDS(ticks) ((ticks) / (TIMER_CLOCK / 1000))

namespace homebutton {

class RemoteSpk { /* size 0x1F4 */
public:
    struct ChanInfo { /* size 0x68, one remote */
        /* 0x00 */ OSAlarm alarm;           /* for trying a command again a little later */
        /* 0x30 */ WENCInfo wencinfo;
        /* 0x50 */ const s16 *in_pcm;       /* the part of the sound still to be sent, NULL: silent */
        /* 0x54 */ int length;              /* bytes left */
        /* 0x58 */ int seId;                /* -1: no sound */
        /* 0x5C */ bool first;              /* the next packet starts a sound */
        /* 0x5D */ s8 vol;                  /* 0 to 10 */
        /* 0x5E */ s8 cannotSendCnt;        /* times in a row that the remote was busy */
        /* 0x60 */ u16 pad;
        /* 0x62 */ bool playReady;
    };

    static RemoteSpk *GetInstance() { return spInstance; }

    void Start();
    void Connect(s32 chan);
    void Play(s32 chan, int seId, s8 vol);
    bool isPlaying(s32 chan) const;

    static void UpdateSpeaker(OSAlarm *alarm, OSContext *context);
    static void SpeakerOnCallback(s32 chan, s32 result);
    static void SpeakerPlayCallback(s32 chan, s32 result);
    static void DelaySpeakerOnCallback(OSAlarm *alarm, OSContext *context);
    static void DelaySpeakerPlayCallback(OSAlarm *alarm, OSContext *context);

    static RemoteSpk *spInstance;

    /* 0x000 */ ChanInfo info[WPAD_MAX_CONTROLLERS];
    /* 0x1A0 */ OSAlarm speakerAlarm;       /* keeps UpdateSpeaker running */
    /* 0x1D0 */ ARCHandle handle;           /* the archive with the sounds */
    /* 0x1EC */ bool available;             /* the archive is there */
    /* 0x1F0 */ void *vtable;
};

class Controller { /* size 0x48 */
public:
    int getChan() const { return chan; }
    f32 getSpeakerVol() const { return spVol; }
    bool isPlayingSound() const { return remotespk->isPlaying(getChan()); }

    void playSound(int id);
    void updateSound();
    void soundOff(int msec);

    static void soundOnCallback(OSAlarm *alarm, OSContext *context);
    static OSAlarm sAlarmSoundOff[WPAD_MAX_CONTROLLERS];

    /* 0x00 */ int chan;
    /* 0x04 */ f32 spVol;                   /* 0.0 to 1.0 */
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ u32 trig;
    /* 0x14 */ u32 hold;
    /* 0x18 */ u32 release;
    /* 0x1C */ bool rumble;
    /* 0x20 */ RemoteSpk *remotespk;
    /* 0x24 */ WPADCallback mOldConnectCallback;
    /* 0x28 */ WPADCallback mOldExtensionCallback;
    /* 0x30 */ OSTime mPlaySoundTime;       /* since when sounds have been playing */
    /* 0x38 */ OSTime mStopSoundTime;       /* since when it has been silent */
    /* 0x40 */ bool mCallbackFlag;
    /* 0x41 */ bool mSoundOffFlag;          /* the speaker is switched off for a moment */
    /* 0x42 */ bool mCheckSoundTimeFlag;    /* mPlaySoundTime is valid */
    /* 0x43 */ bool mCheckSoundIntervalFlag;    /* mStopSoundTime is valid */
    /* 0x44 */ bool mRumbleFlag;            /* the remote may shake */
};

/* Silences the speaker for some time; an alarm calls soundOnCallback at the end of it. */
inline void Controller::soundOff(int msec) {
    int channel = getChan();

    if (WPADIsSpeakerEnabled(channel)) {
        WPADControlSpeaker(channel, WPAD_SPEAKER_MUTE, NULL);
        OSSetAlarmUserData(&sAlarmSoundOff[channel], (void *)channel);
        OSCancelAlarm(&sAlarmSoundOff[channel]);
        OSSetAlarm(&sAlarmSoundOff[channel], MILLISECONDS_TO_TICKS(msec), soundOnCallback);
        mSoundOffFlag = true;
    }
}

} // namespace homebutton

#endif
