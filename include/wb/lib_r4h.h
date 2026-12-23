/* Shared declarations for library functions (C++ part: object model of NW4R g3d).
 * A C file that defines WB_R4H_MP before the include gets the RevoEX wireless structures instead.
 * The class layouts follow the vtables and field accesses of the game; virtual functions are named after NW4R.
 * Include it after "#pragma cplusplus on" and the inlining pragmas. */
#include "types.h"

/* ---------- RevoEX: wireless driver (WD) and multiplayer (MP) ---------- */
#ifdef WB_R4H_WPAD
/* ---------- WPAD: memory of the Wii Remote ---------- */
#include "types.h"

typedef void (*WPADCallback)(s32 chan, s32 result);

typedef struct WPADGameInfo { /* size 0x30, stored twice in the remote */
    /* 0x00 */ s64 timestamp;
    /* 0x08 */ u16 gameTitle[17];
    /* 0x2A */ char gameCode[4];
    /* 0x2E */ u8 gameType;
    /* 0x2F */ u8 checksum;
} WPADGameInfo;

typedef struct WPADCmdQueue WPADCmdQueue;
typedef struct WPADChannelWork { /* start of the state of one channel */
    /* 0x000 */ WPADGameInfo gameInfo;
    /* 0x030 */ u8 unk030[8];
    /* 0x038 */ s32 gameInfoResult[2];         /* result of the first and the second copy */
    /* 0x040 */ u8 unk040[0x120];
    /* 0x160 */ u8 stdCmdQueue[0x75C];         /* WPADCmdQueue and more */
    /* 0x8BC */ s32 status;
    /* 0x8C0 */ u8 unk8C0[0x1C];
    /* 0x8DC */ s32 handshakeFinished;
} WPADChannelWork;

typedef struct WPADMemBlock { /* size 0x14, one running transfer */
    /* 0x00 */ s32 busy;
    /* 0x04 */ const u8 *data;
    /* 0x08 */ u16 len;
    /* 0x0C */ u32 addr;
    /* 0x10 */ WPADCallback callback;
} WPADMemBlock;

enum { REMOTE_OK = 0, REMOTE_NOT_CONNECTED = -1, REMOTE_BUSY = -2, REMOTE_SEND_FAILED = -3, REMOTE_BAD_ARGUMENT = -5, WPAD_EDATA = -6 };
#define WPAD_MAX_BLOCK_LENGTH 16
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#elif defined(WB_R4H_MP)
#ifndef WB_LIB_R4H_MP
#define WB_LIB_R4H_MP

/* OSTime helpers of os/OSTime.h; 0x800000F8 holds the bus clock */
#define OS_TIMER_CLOCK (*(u32 *)0x800000F8 / 4)
#define OSMillisecondsToTicks(ms) ((ms) * (OS_TIMER_CLOCK / 1000))
#define OSMicrosecondsToTicks(us) (((us) * (OS_TIMER_CLOCK / 125000)) / 8)
#define OSTicksToMicroseconds(ticks) (((ticks) * 8) / (OS_TIMER_CLOCK / 125000))

typedef s64 OSTime;

enum { OS_MESSAGE_NOBLOCK = 0, OS_MESSAGE_BLOCK = 1 };

typedef struct IOSVector { /* size 0x8 */
    /* 0x0 */ void *base;
    /* 0x4 */ u32 length;
} IOSVector;

typedef struct OSMessageQueue { /* size 0x20 */
    /* 0x00 */ u8 unk00[0x20];
} OSMessageQueue;

typedef struct OSMutex { /* size 0x18 */
    /* 0x00 */ u8 unk00[0x18];
} OSMutex;

typedef struct OSSemaphore { /* size 0xC */
    /* 0x00 */ s32 count;
    /* 0x04 */ void *queueHead;
    /* 0x08 */ void *queueTail;
} OSSemaphore;

typedef struct OSAlarm { /* size 0x30 */
    /* 0x00 */ s64 unk00[6];
} OSAlarm;

typedef struct OSThread { /* size 0x318 */
    /* 0x000 */ s64 context[0x2C8 / 8];
    /* 0x2C8 */ u16 state;
    /* 0x2CA */ u8 unk2CA[0x4E];
} OSThread;

typedef struct MACAddress { /* size 6 */
    /* 0x0 */ u8 octet[6];
} MACAddress;

typedef struct WDWork { /* size 0xC */
    /* 0x0 */ s32 fd;
    /* 0x4 */ s32 initialized;
    /* 0x8 */ s32 heap;
} WDWork;

enum {
    WD_RESULT_NOT_INITIALIZED = 0x80008000,
    WD_RESULT_ILLEGAL_PARAMETER = 0x80008001,
    WD_RESULT_ALREADY_STARTED = 0x80008006
};

enum {
    WD_IOCTLV_SET_CONFIG = 0x1004,
    WD_IOCTLV_CHANGE_BEACON = 0x1006,
    WD_IOCTLV_MP_SEND_FRAME = 0x1008,
    WD_IOCTLV_RECEIVE_NOTIFICATION = 0x8001
};

/* settings of the wireless driver; copied byte by byte, so the structure is packed */
typedef struct WDConfig { /* size 0x180 */
    /* 0x000 */ u8 unk000[0xAC];
    /* 0x0AC */ u16 mode;
    /* 0x0AE */ u16 beaconPeriod;
    /* 0x0B0 */ u8 maxNodes;
    /* 0x0B1 */ u8 unk0B1;
    /* 0x0B2 */ u16 unk0B2;
    /* 0x0B4 */ u8 channel;
    /* 0x0B5 */ u8 unk0B5[0x83];
    /* 0x138 */ u16 unk138;
    /* 0x13A */ u8 unk13A[0x46];
} __attribute__((packed)) WDConfig;

typedef struct WDInfo { /* size 0x90 */
    /* 0x00 */ MACAddress macAddress;
    /* 0x06 */ u8 unk06[2];
    /* 0x08 */ u16 channelBitmap;
    /* 0x0A */ u8 unk0A[0x86];
} __attribute__((packed)) WDInfo;

/* message of the driver: type 0 = a child joined, 1 = it left, ... */
typedef struct WDNotification { /* size 0x94 */
    /* 0x00 */ u32 type;
    /* 0x04 */ u8 unk04[4];
    /* 0x08 */ MACAddress macAddress;
    /* 0x0E */ u16 aid;
    /* 0x10 */ u16 length;                  /* length of the data; the reason for a disconnection */
    /* 0x12 */ u8 unk12[2];
    /* 0x14 */ u8 data[0x80];
} __attribute__((packed)) WDNotification;

/* parameters of one multi-poll frame; packed like the others */
typedef struct WDMpFrameParam { /* size 0x10 */
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 unk4;
    /* 0x6 */ u16 childSize;
    /* 0x8 */ u16 pollBitmap;
    /* 0xA */ u16 pollTime;
    /* 0xC */ u16 unkC;
    /* 0xE */ u16 unkE;
} __attribute__((packed)) WDMpFrameParam;

#define MP_RESULT_OK 0
#define MP_RESULT_FATAL_ERROR (-1)
#define MP_RESULT_TIMEOUT (-235)
#define MP_RESULT_NOT_INITIALIZED (-236)       /* also: already initialized */
#define MP_RESULT_QUEUE_FULL (-237)
#define MP_RESULT_NO_CHANNEL (-238)
#define MP_RESULT_THREAD_ERROR (-239)
#define MP_RESULT_NO_MEMORY (-240)
#define MP_RESULT_DRIVER_LOCKED (-250)
#define MP_RESULT_ILLEGAL_PARAMETER (-255)
#define MP_RESULT_CANCELED (-256)

enum { MP_MODE_PARENT = 1 };
enum { MP_MAX_NODES = 16, MP_NUM_PRIORITIES = 4 };

/* message to the callback thread; the upper half selects the group */
enum {
    MP_MESSAGE_CALLBACK = 0x00000,
    MP_MESSAGE_REQUEST = 0x10000,
    MP_MESSAGE_ERROR = 0x20000
};
enum { MP_REQUEST_SEND = 0x10001, MP_REQUEST_BEACON = 0x10002 };

struct MPWork;

/* finished request or error as the user's function sees it */
typedef struct MPErrorMessage { /* size 0x10 */
    /* 0x0 */ s32 type;
    /* 0x4 */ s32 result;
    /* 0x8 */ s32 error;
    /* 0xC */ u32 unkC;
} MPErrorMessage;

typedef struct MPIndication { /* size 0x60 */
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 result;
    /* 0x08 */ s32 port;
    /* 0x0C */ void *arg;
    /* 0x10 */ u32 value10;                 /* sender's number, or the destinations of a send request */
    /* 0x14 */ u32 value14;                 /* data, its length or the reason */
    /* 0x18 */ union {
        u32 values[2];
        MACAddress macAddress;
    } u18;
    /* 0x20 */ union {
        u32 value;
        u8 userData[0x20];
    } u20;
    /* 0x40 */ u32 value40;
    /* 0x44 */ u8 unk44[0x1C];
} MPIndication;

typedef struct MPSendRequest { /* size 0x3C */
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 result;
    /* 0x08 */ u32 port;
    /* 0x0C */ void *arg;
    /* 0x10 */ const void *data;
    /* 0x14 */ u32 size;
    /* 0x18 */ u32 destBitmap;
    /* 0x1C */ u32 restBitmap;              /* children that have not answered yet */
    /* 0x20 */ u32 *restBitmapOut;
    /* 0x24 */ u32 sequence;
    /* 0x28 */ s32 blocking;
    /* 0x2C */ OSSemaphore semaphore;
    /* 0x38 */ void (*callback)(s32 result, MPIndication *indication);
} MPSendRequest;

typedef struct MPListNode { /* size 0x10 */
    /* 0x0 */ struct MPListNode *next;
    /* 0x4 */ struct MPListNode *prev;
    /* 0x8 */ struct MPListNode *list;      /* head of the list the node is in */
    /* 0xC */ MPSendRequest *request;
} MPListNode;

typedef struct MPPort { /* size 0x10 */
    /* 0x0 */ void (*callback)(s32 type, MPIndication *indication);
    /* 0x4 */ u32 priority;
    /* 0x8 */ void *arg;
    /* 0xC */ u32 unkC;
} MPPort;

typedef struct MPConfig { /* size 0x1C0 */
    /* 0x000 */ void *(*alloc)(u32 size);
    /* 0x004 */ void (*free)(void *block);
    /* 0x008 */ s32 threadPriority;
    /* 0x00C */ u32 mode;
    /* 0x010 */ u32 ggid;
    /* 0x014 */ u32 tgid;
    /* 0x018 */ u32 channel;
    /* 0x01C */ u32 lifeTime;               /* milliseconds */
    /* 0x020 */ u32 beaconPeriod;
    /* 0x024 */ u32 maxNodes;
    /* 0x028 */ u32 parentMaxSize;
    /* 0x02C */ u32 childMaxSize;
    /* 0x030 */ s32 entryFlag;
    /* 0x034 */ s32 multiBootFlag;
    /* 0x038 */ s32 pollsPerFrame;
    /* 0x03C */ u32 userGameInfoLength;
    /* 0x040 */ u8 userGameInfo[0x70];
    /* 0x0B0 */ void (*indicationCallback)(s32 result, MPIndication *indication);
    /* 0x0B4 */ MPPort ports[MP_MAX_NODES];
    /* 0x1B4 */ u8 unk1B4[0xC];
} MPConfig;

typedef struct MPReceivedFrame { /* size 0x8 */
    /* 0x0 */ void *data;
    /* 0x4 */ u32 length;
} MPReceivedFrame;

/* what a parent tells about its game in the beacon; the number fields are little-endian */
typedef struct MPGameInfo { /* size 0x80 */
    /* 0x00 */ u16 magic;
    /* 0x02 */ u8 version;
    /* 0x03 */ u8 platform;
    /* 0x04 */ u32 ggid;
    /* 0x08 */ u16 tgid;
    /* 0x0A */ u8 userGameInfoLength;
    /* 0x0B */ u8 attribute;                /* 1 = open for new children, 2 = multi-boot */
    /* 0x0C */ u16 parentMaxSize;
    /* 0x0E */ u16 childMaxSize;
    /* 0x10 */ u8 userGameInfo[0x70];
} MPGameInfo;

typedef struct MPWork { /* size 0xF7C0 */
    /* 0x0000 */ MPConfig config __attribute__((aligned(32)));    /* for the driver */
    /* 0x01C0 */ u8 callbackStack[0x2000];
    /* 0x21C0 */ u8 receiveStack[0x2000];
    /* 0x41C0 */ u8 mainStack[0x2000];
    /* 0x61C0 */ u8 notifyStack[0x2000];
    /* 0x81C0 */ u8 receiveBuffers[2][0x2000];
    /* 0xC1C0 */ u8 sendBuffer[0x400];
    /* 0xC5C0 */ WDMpFrameParam frameParam;
    /* 0xC5D0 */ u8 unkC5D0[0x10];
    /* 0xC5E0 */ MPGameInfo gameInfo;
    /* 0xC660 */ WDConfig driverConfig;
    /* 0xC7E0 */ u32 aid;                   /* own number, 0 = parent */
    /* 0xC7E4 */ u32 connectedBitmap;
    /* 0xC7E8 */ u32 channelBitmap;
    /* 0xC7EC */ MACAddress macAddress;
    /* 0xC7F2 */ MACAddress memberAddress[MP_MAX_NODES];
    /* 0xC852 */ u16 receiveSequence[8][MP_MAX_NODES];
    /* 0xC952 */ u16 sendSequence[8];
    /* 0xC968 */ OSThread callbackThread;
    /* 0xCC80 */ OSMessageQueue callbackQueue;
    /* 0xCCA0 */ void *callbackMessages[64];
    /* 0xCDA0 */ OSMessageQueue sendBufferQueue;
    /* 0xCDC0 */ void *sendBufferMessages[32];
    /* 0xCE40 */ MPSendRequest sendRequests[32];
    /* 0xD5C0 */ u32 linkLevels[MP_MAX_NODES][16];
    /* 0xD9C0 */ u32 linkLevelIndex[MP_MAX_NODES];
    /* 0xDA00 */ u32 lastTick[MP_MAX_NODES];
    /* 0xDA40 */ u16 disconnectReason[MP_MAX_NODES];
    /* 0xDA60 */ OSMessageQueue beaconQueue;
    /* 0xDA80 */ void *beaconMessages[32];
    /* 0xDB00 */ u8 unkDB00[0x1C];
    /* 0xDB1C */ OSMutex beaconMutex;
    /* 0xDB34 */ u32 vtsf;                  /* offset between frame clock and radio clock */
    /* 0xDB38 */ u16 tsfHistory[10];
    /* 0xDB4C */ u32 tsfIndex;
    /* 0xDB50 */ u32 tsfCount;
    /* 0xDB54 */ OSMessageQueue receiveQueue;
    /* 0xDB74 */ void *receiveMessages[32];
    /* 0xDBF4 */ OSMessageQueue pollQueue;
    /* 0xDC14 */ void *pollMessages[1];
    /* 0xDC18 */ OSThread receiveThread;
    /* 0xDF30 */ OSThread mainThread;
    /* 0xE248 */ OSAlarm pollAlarm;
    /* 0xE278 */ OSAlarm frameAlarm;
    /* 0xE2A8 */ OSAlarm secondAlarm;
    /* 0xE2D8 */ OSSemaphore pollSemaphore;
    /* 0xE2E4 */ OSSemaphore frameSemaphore;
    /* 0xE2F0 */ OSMessageQueue frameQueue;
    /* 0xE310 */ void *frameMessages[1];
    /* 0xE318 */ OSTime nextFrameTime __attribute__((aligned(8)));
    /* 0xE320 */ s32 pollsLeft;
    /* 0xE324 */ OSMutex listMutex;
    /* 0xE33C */ MPListNode sendLists[8];   /* two for each priority: answers missing, new */
    /* 0xE3BC */ MPListNode sentList;
    /* 0xE3CC */ MPListNode freeList;
    /* 0xE3DC */ MPListNode listNodes[32];
    /* 0xE5DC */ s32 waitCount;
    /* 0xE5E0 */ s32 waiting;
    /* 0xE5E4 */ OSSemaphore waitSemaphore;
    /* 0xE5F0 */ OSThread notifyThread;
    /* 0xE908 */ MPIndication requestIndication;
    /* 0xE968 */ MPIndication callbackBuffers[32];
    /* 0xF568 */ OSMessageQueue callbackBufferQueue;
    /* 0xF588 */ void *callbackBufferMessages[32];
    /* 0xF608 */ MPReceivedFrame receivedFrames[32];
    /* 0xF708 */ OSMessageQueue receivedFrameQueue;
    /* 0xF728 */ void *receivedFrameMessages[32];
    /* 0xF7A8 */ u32 maxSendSize;
    /* 0xF7AC */ u32 maxReceiveSize;
    /* 0xF7B0 */ u8 unkF7B0[0x10];
} MPWork;

/* ---------- RevoEX: network configuration (NCD) ---------- */
enum {
    NCD_RESULT_FATAL_ERROR = -1,
    NCD_RESULT_FAILURE = -2,
    NCD_RESULT_INVALID_LOCK = -3,
    NCD_RESULT_NOT_A_THREAD = -5,
    NCD_RESULT_NOT_FOUND = -8
};
enum { NCD_IOCTLV_LOCK_WIRELESS_DRIVER = 1, NCD_IOCTLV_UNLOCK_WIRELESS_DRIVER = 2 };
#define NCD_BUFFER_SIZE 0x1B60

typedef struct NCDResult { /* size 0x20 */
    /* 0x00 */ s32 result;
    /* 0x04 */ s32 value;
    /* 0x08 */ u8 unk08[0x18];
} NCDResult;
typedef struct NCDWork { /* size 0x60 */
    /* 0x00 */ OSMutex mutex;
    /* 0x18 */ u8 unk18[8];
    /* 0x20 */ NCDResult result;
    /* 0x40 */ IOSVector vectors[4];
} NCDWork;

#endif
#elif defined(WB_R4H_HBM)
/* ---------- Home Button menu, C++ part ---------- */
#ifndef WB_LIB_R4H_HBM_H
#define WB_LIB_R4H_HBM_H
#include "types.h"

typedef s64 HBMTime;
struct OSContext;
struct OSAlarm { /* size 0x30 */
    s64 data[6];
};
typedef void (*HBMWPADCallback)(s32 chan, s32 result);
typedef void (*HBMAlarmCallback)(OSAlarm *alarm, OSContext *context);
struct HBMVec2Data {
    f32 x;
    f32 y;
};
struct HBMVec2 : public HBMVec2Data {
    HBMVec2() {}
    HBMVec2(f32 fx, f32 fy) {
        x = fx;
        y = fy;
    }
};

struct HBMKPADStatus { /* start of KPADStatus */
    /* 0x00 */ u32 hold;
    /* 0x04 */ u32 trig;
    /* 0x08 */ u32 release;
    /* 0x0C */ u8 unk0C[0x14];
    /* 0x20 */ HBMVec2 pos;
    /* 0x28 */ u8 unk28[0x34];
    /* 0x5C */ u8 dev_type;
    /* 0x5D */ s8 wpad_err;
    /* 0x5E */ u8 dpd_valid_fg;
    /* 0x5F */ u8 data_format;
    /* 0x60 */ u32 cl_hold;                    /* classic controller */
    /* 0x64 */ u32 cl_trig;
    /* 0x68 */ u32 cl_release;
};
struct HBMKPadData { /* size 0x10 */
    /* 0x0 */ HBMKPADStatus *kpad;
    /* 0x4 */ HBMVec2 pos;
    /* 0xC */ u32 use_devtype;
};

enum {
    WPAD_MAX_CONTROLLERS = 4,
    WPAD_DEV_CLASSIC = 2,
    REMOTE_ADDON_STARTING = 255,
    REMOTE_OK = 0,
    REMOTE_NOT_CONNECTED = -1,
    REMOTE_BUSY = -2,
    REMOTE_SPEAKER_OFF = 0,
    WPAD_SPEAKER_MUTE = 2
};
#define OSMillisecondsToTicks(ms) ((*(u32 *)0x800000F8 / 4 / 1000) * (ms))

namespace homebutton {

struct HBMControllerInfo { /* size 0x18, WPADInfo */
    /* 0x00 */ u32 dpd;
    /* 0x04 */ u32 speaker;
    /* 0x08 */ u32 attach;
    /* 0x0C */ u32 lowBat;
    /* 0x10 */ u32 nearempty;
    /* 0x14 */ u8 battery;
    /* 0x15 */ u8 led;
    /* 0x16 */ u8 protocol;
    /* 0x17 */ u8 firmware;
};

class RemoteSpk { /* size 0x1F4 */
public:
    s32 isPlaying(long chan) const;

    /* 0x000 */ u8 unk000[0x1F0];
    virtual ~RemoteSpk();                      /* vtable pointer at 0x1F0 */
};

class Controller { /* size 0x48 */
public:
    bool isPlayReady() const;
    void playSound(int id);
    void stopMotor();
    s32 getChan() const { return mHBController.chan; }
    s32 isPlayingSound() const { return remotespk->isPlaying(getChan()); }
    bool isRumbling() const { return mHBController.rumble; }
    void setKpad(const HBMKPadData *con, bool updatePos);
    void setInValidPos();
    static void soundOnCallback(OSAlarm *alarm, OSContext *context);
    inline void soundOff(s32 msec);

    static OSAlarm sAlarmSoundOff[WPAD_MAX_CONTROLLERS];
    static Controller *sThis[WPAD_MAX_CONTROLLERS];

    /* 0x00 */ struct HBController { /* size 0x20 */
        /* 0x00 */ s32 chan;
        /* 0x04 */ f32 spVol;
        /* 0x08 */ f32 x;
        /* 0x0C */ f32 y;
        /* 0x10 */ u32 trig;
        /* 0x14 */ u32 hold;
        /* 0x18 */ u32 release;
        /* 0x1C */ bool rumble;
    } mHBController;
    /* 0x20 */ RemoteSpk *remotespk;
    /* 0x24 */ HBMWPADCallback mOldConnectCallback;
    /* 0x28 */ HBMWPADCallback mOldExtensionCallback;
    /* 0x30 */ HBMTime mPlaySoundTime;
    /* 0x38 */ HBMTime mStopSoundTime;
    /* 0x40 */ bool mCallbackFlag;
    /* 0x41 */ bool mSoundOffFlag;
    /* 0x42 */ bool mCheckSoundTimeFlag;
    /* 0x43 */ bool mCheckSoundIntervalFlag;
    /* 0x44 */ bool mRumbleFlag;
};

} // namespace homebutton

namespace nw4hbm {
namespace lyt {

class Pane { /* size 0xD4 */
public:
    virtual ~Pane();                           /* slot 0x08 */
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual u8 GetVtxColorElement(u32 idx) const;              /* slot 0x34 */
    virtual void SetVtxColorElement(u32 idx, u8 value);        /* slot 0x38 */
    virtual Pane *FindPaneByName(const char *name, bool recursive);     /* slot 0x3C */
    void SetVisible(bool visible) { mFlag = (u8)(mFlag & ~1) | (visible ? 1 : 0); }
    void SetScale(const HBMVec2 &scale) { mScale = scale; }

    /* 0x04 */ u8 unk04[0x40];
    /* 0x44 */ HBMVec2 mScale;
    /* 0x4C */ u8 unk4C[0x80];
    /* 0xCC */ u8 unkCC;
    /* 0xCD */ u8 mAlpha;
    /* 0xCE */ u8 unkCE;
    /* 0xCF */ u8 mFlag;                       /* bit 0: visible */
};
class DrawInfo;
class Layout {
public:
    virtual ~Layout();                         /* slot 0x08 */
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void Draw(const DrawInfo &drawInfo);               /* slot 0x28 */
    Pane *GetRootPane() const { return mpRootPane; }

    /* 0x04 */ u8 unk04[0xC];
    /* 0x10 */ Pane *mpRootPane;
};
class ArcResourceAccessor {
public:
    virtual ~ArcResourceAccessor();            /* slot 0x08 */
};
class DrawInfo { /* size 0x54 */
public:
    /* 0x00 */ u8 unk00[0x50];
    /* 0x50 */ struct {
        u8 bMultipleViewMtxOnDraw : 1;
        u8 bInfluencedAlpha : 1;
        u8 bLocationAdjust : 1;
        u8 bInvisiblePaneCalculateMtx : 1;
        u8 : 4;
    } mFlag;
};

} // namespace lyt
} // namespace nw4hbm

namespace homebutton {

struct HBMDataInfo {
    /* 0x00 */ void *layoutBuf;
    /* 0x04 */ void *spkSeBuf;
    /* 0x08 */ void *msgBuf;
    /* 0x0C */ void *configBuf;
    /* 0x10 */ void *mem;
    /* 0x14 */ s32 (*sound_callback)(s32 event, s32 num);
    /* 0x18 */ s32 backFlag;
    /* 0x1C */ s32 region;
    /* 0x20 */ s32 cursor;
    /* 0x24 */ s32 messageFlag;
    /* 0x28 */ u32 configBufSize;
    /* 0x2C */ u32 memSize;
    /* 0x30 */ f32 frameDelta;
    /* 0x34 */ HBMVec2 adjust;
};

class FrameController { /* size 0x18 */
public:
    enum { STATE_STOP, STATE_PLAY };
    virtual ~FrameController();                /* slot 0x08 */
    void initFrame();
    void start() {
        initFrame();
        mState = STATE_PLAY;
    }

    /* 0x04 */ u8 unk04[0x10];
    /* 0x14 */ s32 mState;
};
class GroupAnmController : public FrameController {
public:
    virtual ~GroupAnmController();             /* slot 0x08 */
};
struct AnmTable { /* which animation belongs to which pane or group */
    /* 0x0 */ s32 pane;
    /* 0x4 */ s32 anm;
};

namespace gui {
class PaneComponent {
public:
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4C();
    virtual void setTriggerTarget(bool flag);                  /* slot 0x50 */
    virtual void f54();
    virtual void f58();
    virtual void f5C();
    virtual void f60();
    virtual nw4hbm::lyt::Pane *getPane();      /* slot 0x64 */
};
class PaneManager {
public:
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual ~PaneManager();                    /* slot 0x1C */
    virtual void f20();
    virtual void f24();
    virtual PaneComponent *getComponent(u32 id);               /* slot 0x28 */
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual PaneComponent *getPaneComponentByPane(nw4hbm::lyt::Pane *pane);     /* slot 0x4C */
};
} // namespace gui

class HomeButton;
struct HomeButtonEventHandler { /* size 0xC */
    /* 0x0 */ void *vtable;
    /* 0x4 */ gui::PaneManager *mpManager;
    /* 0x8 */ HomeButton *mpHomeButton;
};

class BlackFader { /* size 0x10 */
public:
    enum State { STATE_NONE, STATE_FORWARD, STATE_BACKWARD };

    void init(s32 maxFrame) {
        frame_ = 0;
        maxFrame_ = maxFrame;
        state_ = STATE_NONE;
    }
    void setColor(u8 r, u8 g, u8 b) {
        red_ = r;
        green_ = g;
        blue_ = b;
    }

    /* 0x0 */ s32 frame_;
    /* 0x4 */ s32 maxFrame_;
    /* 0x8 */ s32 state_;
    /* 0xC */ bool flag;
    /* 0xD */ u8 red_;
    /* 0xE */ u8 green_;
    /* 0xF */ u8 blue_;
};

struct AXFX_REVERBHI { /* size 0x160 */
    /* 0x000 */ u8 unk000[0x148];
    /* 0x148 */ f32 coloration;
    /* 0x14C */ f32 mix;
    /* 0x150 */ f32 time;
    /* 0x154 */ f32 damping;
    /* 0x158 */ f32 preDelay;
    /* 0x15C */ f32 crosstalk;
};

class HomeButton { /* size 0x7A0 */
public:
    Controller *getController(s32 chan) { return mpController[chan]; }
    inline void setSpeakerAlarm(int chan, int msec);
    inline void setSimpleSyncAlarm(int type);

    /* 0x000 */ s32 mSequence;
    /* 0x004 */ const HBMDataInfo *mpHBInfo;
    /* 0x008 */ const void *extraInfo_;
    /* 0x00C */ s32 mButtonNum;
    /* 0x010 */ s32 mAnmNum;
    /* 0x014 */ s32 mState;
    /* 0x018 */ s32 mSelectAnmNum;
    /* 0x01C */ s32 mMsgCount;
    /* 0x020 */ s32 mPaneCounter[14];
    /* 0x058 */ s32 mPadDrawTime[WPAD_MAX_CONTROLLERS];
    /* 0x068 */ s32 mForcusSEWaitTime;
    /* 0x06C */ s32 mBar0AnmRev;
    /* 0x070 */ s32 mBar1AnmRev;
    /* 0x074 */ s32 mBar0AnmRevHold;
    /* 0x078 */ s32 mBar1AnmRevHold;
    /* 0x07C */ s32 mGetPadInfoTime;
    /* 0x080 */ bool mControllerFlag[WPAD_MAX_CONTROLLERS];
    /* 0x084 */ s32 mVolumeNum;
    /* 0x088 */ s32 connectedCount_;
    /* 0x08C */ bool mVibFlag;
    /* 0x08D */ bool mControlFlag;
    /* 0x08E */ bool mLetterFlag;
    /* 0x08F */ bool mAdjustFlag;
    /* 0x090 */ bool mReassignedFlag;
    /* 0x091 */ bool mSimpleSyncFlag;
    /* 0x092 */ bool mEndSimpleSyncFlag;
    /* 0x093 */ bool fourthConnected_;
    /* 0x094 */ bool mInitFlag;
    /* 0x095 */ bool mForceSttInitProcFlag;
    /* 0x096 */ bool mForceSttFadeInProcFlag;
    /* 0x097 */ bool mEndInitSoundFlag;
    /* 0x098 */ bool mForceStopSyncFlag;
    /* 0x099 */ bool mForceEndMsgAnmFlag;
    /* 0x09A */ bool mStartBlackOutFlag;
    /* 0x09C */ s32 mSoundRetryCnt;
    /* 0x0A0 */ s32 mDialogFlag[4];
    /* 0x0B0 */ char *mpLayoutName;
    /* 0x0B4 */ char *mpAnmName;
    /* 0x0B8 */ s32 mSelectBtnNum;
    /* 0x0BC */ u16 *mpText[60];               /* two-dimensional in the original */
    /* 0x1AC */ HBMControllerInfo mWpadInfo[WPAD_MAX_CONTROLLERS];
    /* 0x20C */ HBMWPADCallback mSimpleSyncCallback;
    /* 0x210 */ f32 mOnPaneVibFrame[4];
    /* 0x220 */ f32 mOnPaneVibWaitFrame[4];
    /* 0x230 */ s32 mWaitStopMotorCount;
    /* 0x234 */ s32 mDisConnectCount;
    /* 0x238 */ nw4hbm::lyt::Layout *mpLayout;
    /* 0x23C */ nw4hbm::lyt::Layout *mpCursorLayout[WPAD_MAX_CONTROLLERS];
    /* 0x24C */ nw4hbm::lyt::ArcResourceAccessor *mpResAccessor;
    /* 0x250 */ gui::PaneManager *mpPaneManager;
    /* 0x254 */ HomeButtonEventHandler *mpHomeButtonEventHandler;
    /* 0x258 */ nw4hbm::lyt::DrawInfo mDrawInfo;
    /* 0x2A9 */ u8 unk2A9[3];
    /* 0x2AC */ Controller *mpController[WPAD_MAX_CONTROLLERS];
    /* 0x2BC */ RemoteSpk *mpRemoteSpk;
    /* 0x2C0 */ GroupAnmController *mpAnmController[12];
    /* 0x2F0 */ GroupAnmController *mpGroupAnmController[74];
    /* 0x418 */ GroupAnmController *mpPairGroupAnmController[15];
    /* 0x454 */ BlackFader mFader;
    /* 0x468 */ OSAlarm mAlarm[WPAD_MAX_CONTROLLERS];
    /* 0x528 */ OSAlarm mSpeakerAlarm[WPAD_MAX_CONTROLLERS];
    /* 0x5E8 */ OSAlarm mSimpleSyncAlarm;
    /* 0x618 */ s32 screenIsBlack;
    /* 0x61C */ s32 iReConnectTime;
    /* 0x620 */ s32 iReConnectTime2;
    /* 0x624 */ u16 mAppVolume[3];
    /* 0x62A */ u16 batteryLow_;
    /* 0x62C */ void *mAxFxAlloc;
    /* 0x630 */ void *mAxFxFree;
    /* 0x634 */ AXFX_REVERBHI mAxFxReverb;
    /* 0x794 */ void *mAuxCallback;
    /* 0x798 */ void *mpAuxContext;
    /* 0x79C */ f32 mFadeOutSeTime;
};

} // namespace homebutton
#endif
#else
#ifndef WB_LIB_R4H_H
#define WB_LIB_R4H_H
#include "types.h"

struct MEMAllocator;

/* GXTransform.h defines this helper as a plain static function, so every C++ file that includes the GX headers compiles it
 * first (and drops it when it is not used). That changes the register choice of some later functions: a file that needs it
 * defines WB_WITH_GX_TRANSFORM before the include. */
#ifdef WB_WITH_GX_TRANSFORM
extern "C" {
void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 nearZ, f32 farZ);
static void GXSetViewportv(const f32 view[6]) {
    GXSetViewport(view[0], view[1], view[2], view[3], view[4], view[5]);
}
}
#endif

namespace nw4r {
namespace g3d {


/* ---------- resource handles ---------- */

/* a handle to file data; offsets inside the data count from its start, 0 = absent */
template <typename T> class ResCommon {
public:
    explicit ResCommon(void *ptr) : data((T *)ptr) {}
    bool IsValid() const { return data != NULL; }
    T *ptr() const { return data; }
    T &ref() const { return *data; }
    template <typename TTo> TTo *ofs_to_ptr(s32 offset) const {
        u8 *base = (u8 *)data;
        if (offset != 0) {
            return (TTo *)(base + offset);
        }
        return NULL;
    }
    template <typename TTo> TTo ofs_to_obj(s32 offset) const {
        u8 *base = (u8 *)data;
        if (offset != 0) {
            return TTo(base + offset);
        }
        return TTo(NULL);
    }

    /* 0x0 */ T *data;
};

struct ResNameData {
    /* 0x0 */ u32 len;
    /* 0x4 */ char str[4];
};
class ResName : public ResCommon<const ResNameData> {
public:
    explicit ResName(const void *ptr) : ResCommon<const ResNameData>((void *)ptr) {}
};

struct ResDicNodeData { /* size 0x10 */
    /* 0x0 */ u16 ref;
    /* 0x2 */ u16 flag;
    /* 0x4 */ u16 idxLeft;
    /* 0x6 */ u16 idxRight;
    /* 0x8 */ s32 ofsString;
    /* 0xC */ s32 ofsData;
};
struct ResDicData {
    /* 0x0 */ u32 size;
    /* 0x4 */ u32 numData;
    /* 0x8 */ ResDicNodeData data[1];           /* entry 0 is the root of the tree */
};
class ResDic : public ResCommon<ResDicData> {
public:
    explicit ResDic(void *ptr) : ResCommon<ResDicData>(ptr) {}
    ResDicData &ref() const { return *ptr(); }
    void *operator[](const char *name) const;
    void *operator[](const ResName name) const;
    void *operator[](int index) const {
        if (IsValid()) {
            return ofs_to_ptr<void>(ref().data[index + 1].ofsData);
        }
        return NULL;
    }
    u32 GetNumData() const {
        if (IsValid()) {
            return ptr()->numData;
        }
        return 0;
    }
};

/* start of every resource block */
struct ResBlockHeaderData {
    /* 0x0 */ char kind[4];
    /* 0x4 */ u32 size;
};
/* name of a group of a resource file; the variables are aligned to 32 bytes, which also changes the generated code */
#define WB_RES_NAME(var) extern nw4r::g3d::ResNameData27 var __attribute__((aligned(32)))
#define WB_RES_NAME_DEF(var, text) static nw4r::g3d::ResNameData27 var __attribute__((aligned(32))) = { sizeof(text) - 1, text }
struct ResNameData27 {
    /* 0x00 */ u32 len;
    /* 0x04 */ char str[28];
};

struct ResFileData {
    /* 0x00 */ char kind[4];
    /* 0x04 */ u16 byteOrder;
    /* 0x06 */ u16 version;
    /* 0x08 */ u32 fileSize;
    /* 0x0C */ u16 headerSize;
    /* 0x0E */ u16 numBlocks;
    /* 0x10 */ ResBlockHeaderData dictHeader;
    /* 0x18 */ ResDicData topLevel;            /* one entry for each kind of resource */
};
class ResFile : public ResCommon<ResFileData> {
public:
    explicit ResFile(void *ptr) : ResCommon<ResFileData>(ptr) {}
    ResFileData &ref() const { return *ptr(); }
};

struct ResAnmScnData {
    /* 0x00 */ ResBlockHeaderData header;
    /* 0x08 */ u32 revision;
    /* 0x0C */ s32 ofsParent;
    /* 0x10 */ s32 ofsTopLevelDic;             /* light sets, lights, fogs, cameras */
};
class ResAnmScn : public ResCommon<ResAnmScnData> {
public:
    explicit ResAnmScn(void *ptr) : ResCommon<ResAnmScnData>(ptr) {}
};

/* handles whose data is not needed yet */
#define WB_RES_HANDLE(name)                                        \
    struct name##Data;                                             \
    class name : public ResCommon<name##Data> {                    \
    public:                                                        \
        explicit name(void *ptr) : ResCommon<name##Data>(ptr) {}   \
    }
WB_RES_HANDLE(ResTex);
WB_RES_HANDLE(ResMat);
WB_RES_HANDLE(ResShp);
WB_RES_HANDLE(ResNode);
WB_RES_HANDLE(ResByteCode);
WB_RES_HANDLE(ResAnmChr);
WB_RES_HANDLE(ResAnmVis);
WB_RES_HANDLE(ResAnmClr);
WB_RES_HANDLE(ResAnmTexPat);
WB_RES_HANDLE(ResAnmTexSrt);
WB_RES_HANDLE(ResAnmShp);
WB_RES_HANDLE(ResAnmAmbLight);
WB_RES_HANDLE(ResAnmLight);
WB_RES_HANDLE(ResAnmFog);
WB_RES_HANDLE(ResAnmCamera);

struct ResMdlData {
    /* 0x00 */ ResBlockHeaderData header;
    /* 0x08 */ u32 revision;
    /* 0x0C */ s32 ofsParent;
    /* 0x10 */ s32 ofsByteCodeDic;
    /* 0x14 */ s32 ofsNodeDic;
    /* 0x18 */ s32 ofsVtxPosDic;
    /* 0x1C */ s32 ofsVtxNrmDic;
    /* 0x20 */ s32 ofsVtxClrDic;
    /* 0x24 */ s32 ofsVtxTexCoordDic;
    /* 0x28 */ s32 ofsVtxFurVecDic;
    /* 0x2C */ s32 ofsVtxFurPosDic;
    /* 0x30 */ s32 ofsMatDic;
    /* 0x34 */ s32 ofsTevDic;
    /* 0x38 */ s32 ofsShpDic;
};
class ResMdl : public ResCommon<ResMdlData> {
public:
    explicit ResMdl(void *ptr) : ResCommon<ResMdlData>(ptr) {}
};


/* length and text of a class name; its address identifies the class */
struct TypeName {
    /* 0x0 */ u32 len;
    /* 0x4 */ char str[12];         /* padded, 12 to 28 bytes */
};

/* the same with its real size, for the files that define their class names; N = sizeof(text) */
template <u32 N> struct TypeNameData {
    /* 0x0 */ u32 len;
    /* 0x4 */ char str[(N + 1 + 3) & ~3];
};
#define WB_G3D_DEFINE_TYPE_NAME(var, text) static const TypeNameData<sizeof(text)> var = { sizeof(text), text }

}
}

extern "C" {
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d6G3dObj;
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d6AnmObj;
}

namespace nw4r {
namespace g3d {

/* type information handle: compares by the address of the name */
class TypeObj {
public:
    TypeObj(const TypeName &typeName) : name(&typeName) {}
    template <u32 N> TypeObj(const TypeNameData<N> &data) { *(const void **)&name = &data; }
    u32 GetTypeID() const { return (u32)name; }
    const char *GetTypeName() const { return name->str; }
    bool operator==(const TypeObj &other) const { return GetTypeID() == other.GetTypeID(); }

    /* 0x0 */ const TypeName *name;
};

#define WB_G3D_TYPE(typeName) static TypeObj GetTypeObjStatic() { return TypeObj(typeName); }

/* tasks given to G3dProc */
enum G3dProcTask {
    G3DPROC_CALC_WORLD = 1,
    G3DPROC_CALC_MAT,
    G3DPROC_CALC_VTX,
    G3DPROC_CALC_VIEW,
    G3DPROC_GATHER_SCNOBJ,
    G3DPROC_DRAW_OPA,
    G3DPROC_DRAW_XLU,
    G3DPROC_UPDATEFRAME,
    G3DPROC_CHILD_DETACHED = 0x10001,
    G3DPROC_ATTACH_PARENT,
    G3DPROC_DETACH_PARENT,
    G3DPROC_ZSORT
};

class G3dObj {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d6G3dObj)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic(); }   /* 0x08 */
    virtual void G3dProc(u32 task, u32 param, void *info) = 0;                              /* 0x0C */
    virtual ~G3dObj();                                                                      /* 0x10 */
    virtual TypeObj GetTypeObj() const;                                                     /* 0x14 */
    virtual const char *GetTypeName() const;                                                /* 0x18 */
    G3dObj(MEMAllocator *allocator, G3dObj *owner) : parent(owner), heap(allocator) {}
    static void operator delete(void *) {}          /* the memory belongs to the allocator */

    /* vtable at 0x0 */
    /* 0x4 */ G3dObj *parent;
    /* 0x8 */ MEMAllocator *heap;
};

class AnmObj : public G3dObj {
public:
    enum AnmFlag { FLAG_NEED_UPDATE = 1, FLAG_CACHE_OBSOLETE = 2, FLAG_ANM_BOUND = 4, FLAG_USE_QUATERNION_ROTATION_BLEND = 8 };

    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d6AnmObj)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : G3dObj::IsDerivedFrom(type); }
    virtual void SetFrame(f32 frame) = 0;           /* 0x1C */
    virtual f32 GetFrame() const = 0;               /* 0x20 */
    virtual void UpdateFrame() = 0;                 /* 0x24 */
    virtual void SetUpdateRate(f32 rate) = 0;       /* 0x28 */
    virtual f32 GetUpdateRate() const = 0;          /* 0x2C */
    virtual bool Bind(ResMdl mdl) = 0;              /* 0x30 */
    virtual void Release();                         /* 0x34 */
    void SetAnmFlag(AnmFlag flag, bool value);
    bool TestAnmFlag(AnmFlag flag) const;

    /* 0xC */ u32 flags;
};

/* frame counter of the animations that play a resource */
class FrameCtrl {
public:
    f32 GetFrm() const { return frame; }
    void SetFrm(f32 value) { frame = playPolicy(startFrame, endFrame, value); }
    f32 GetRate() const { return updateRate; }
    void SetRate(f32 rate) { updateRate = rate; }

    /* 0x00 */ f32 frame;
    /* 0x04 */ f32 updateRate;
    /* 0x08 */ f32 startFrame;
    /* 0x0C */ f32 endFrame;
    /* 0x10 */ f32 (*playPolicy)(f32 start, f32 end, f32 frame);
};

enum { BINDING_ID_MASK = 0x3FFF, BINDING_INVALID = 0x4000, BINDING_UNDEFINED = 0x8000 };

}
}

namespace nw4r {
namespace g3d {
/* texture transforms of one material */
struct TexSrtAnmResult { /* size 0xE8 */
    /* 0x00 */ u32 flags;                      /* 0 = no result */
    /* 0x04 */ u8 unk04[0xE4];
};
}
}

extern "C" {
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d6ScnObj;
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d7ScnLeaf;
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d8ScnGroup;
extern const nw4r::g3d::TypeName nw4r_g3d_ScnRoot_typeObj;                   /* "ScnRoot" */
extern const nw4r::g3d::TypeName nw4r_g3d_ScnLOD_typeObj;                    /* "ScnLOD" */
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple;
/* class names; the comment gives the text when the symbol does not */
extern const nw4r::g3d::TypeName nw4r_g3d_AnmObjVis_typeObj;   /* "AnmObjVis" */
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d12AnmObjVisRes;
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d12AnmObjMatClr;
extern const nw4r::g3d::TypeName lbl_80265840;   /* "AnmObjMatClrNode" */
extern const nw4r::g3d::TypeName lbl_80265858;   /* "AnmObjMatClrOverride" */
extern const nw4r::g3d::TypeName lbl_80265878;   /* "AnmObjMatClrRes" */
extern const nw4r::g3d::TypeName lbl_80265890;   /* "AnmObjTexPat" */
extern const nw4r::g3d::TypeName lbl_802658A8;   /* "AnmObjTexPatNode" */
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d20AnmObjTexPatOverride;
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d15AnmObjTexPatRes;
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d12AnmObjTexSrt;
extern const nw4r::g3d::TypeName lbl_80265910;   /* "AnmObjTexSrtNode" */
extern const nw4r::g3d::TypeName lbl_80265928;   /* "AnmObjTexSrtOverride" */
extern const nw4r::g3d::TypeName lbl_80265948;   /* "AnmObjTexSrtRes" */
extern const nw4r::g3d::TypeName lbl_80265960;   /* "AnmObjChr" */
extern const nw4r::g3d::TypeName TYPE_NAME__Q34nw4r3g3d13AnmObjChrNode;   /* "AnmObjChrNode" */
extern const nw4r::g3d::TypeName lbl_80265984;   /* "AnmObjChrBlend" */
extern const nw4r::g3d::TypeName lbl_80265998;   /* "AnmObjChrRes" */
extern const nw4r::g3d::TypeName lbl_802659B0;   /* "AnmObjShp" */
extern const nw4r::g3d::TypeName lbl_802659C0;   /* "AnmObjShpRes" */
}

namespace nw4r {
namespace g3d {

class AnmObjVisRes;

class AnmObjVis : public AnmObj {
public:
    WB_G3D_TYPE(nw4r_g3d_AnmObjVis_typeObj)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObj::IsDerivedFrom(type); }
    virtual ~AnmObjVis() {}
    virtual void Release();
    virtual bool GetResult(u32 index) = 0;                      /* 0x38 */
    virtual AnmObjVisRes *Attach(int index, AnmObjVisRes *res);          /* 0x3C */
    virtual AnmObjVisRes *Detach(int index);                       /* 0x40 */
    bool TestExistence(u32 index) const { return !(binding[index] & (BINDING_UNDEFINED | BINDING_INVALID)); }
    bool TestDefined(u32 index) const { return !(binding[index] & BINDING_UNDEFINED); }

    /* 0x10 */ int numBinding;
    /* 0x14 */ u16 *binding;
};

class AnmObjVisRes : public AnmObjVis, public FrameCtrl {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d12AnmObjVisRes)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjVis::IsDerivedFrom(type); }
    virtual ~AnmObjVisRes() {}

    /* 0x18 FrameCtrl */
    /* 0x2C */ void *resource;
};

class AnmObjMatClrRes;

class AnmObjMatClr : public AnmObj {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d12AnmObjMatClr)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObj::IsDerivedFrom(type); }
    virtual ~AnmObjMatClr() {}
    virtual void Release();
    virtual const struct ClrAnmResult *GetResult(ClrAnmResult *result, u32 index) = 0;   /* 0x38 */
    virtual AnmObjMatClrRes *Attach(int index, AnmObjMatClrRes *res);   /* 0x3C */
    virtual AnmObjMatClrRes *Detach(int index);                 /* 0x40 */
    virtual void DetachAll();                              /* 0x44 */
    bool TestExistence(u32 index) const { return !(binding[index] & (BINDING_UNDEFINED | BINDING_INVALID)); }
    bool TestDefined(u32 index) const { return !(binding[index] & BINDING_UNDEFINED); }

    /* 0x10 */ int numBinding;
    /* 0x14 */ u16 *binding;
};

class AnmObjMatClrNode : public AnmObjMatClr {
public:
    WB_G3D_TYPE(lbl_80265840)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjMatClr::IsDerivedFrom(type); }
    virtual ~AnmObjMatClrNode() { DetachAll(); }
    virtual void DetachAll();

    /* 0x18 */ int numChildren;
    /* 0x1C */ AnmObjMatClrRes **children;
};

class AnmObjMatClrOverride : public AnmObjMatClrNode {
public:
    WB_G3D_TYPE(lbl_80265858)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjMatClrNode::IsDerivedFrom(type); }
    virtual ~AnmObjMatClrOverride() {}
};

class AnmObjMatClrRes : public AnmObjMatClr, public FrameCtrl {
public:
    WB_G3D_TYPE(lbl_80265878)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjMatClr::IsDerivedFrom(type); }
    virtual ~AnmObjMatClrRes() {}

    /* 0x18 FrameCtrl */
    /* 0x2C */ void *resource;
};

class AnmObjTexPatRes;

class AnmObjTexPat : public AnmObj {
public:
    WB_G3D_TYPE(lbl_80265890)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObj::IsDerivedFrom(type); }
    virtual ~AnmObjTexPat() {}
    virtual void Release();
    virtual const struct TexPatAnmResult *GetResult(TexPatAnmResult *result, u32 index) = 0;   /* 0x38 */
    virtual AnmObjTexPatRes *Attach(int index, AnmObjTexPatRes *res);   /* 0x3C */
    virtual AnmObjTexPatRes *Detach(int index);                 /* 0x40 */
    virtual void DetachAll();                              /* 0x44 */
    bool TestExistence(u32 index) const { return !(binding[index] & (BINDING_UNDEFINED | BINDING_INVALID)); }
    bool TestDefined(u32 index) const { return !(binding[index] & BINDING_UNDEFINED); }

    /* 0x10 */ int numBinding;
    /* 0x14 */ u16 *binding;
};

class AnmObjTexPatNode : public AnmObjTexPat {
public:
    WB_G3D_TYPE(lbl_802658A8)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjTexPat::IsDerivedFrom(type); }
    virtual ~AnmObjTexPatNode() { DetachAll(); }
    virtual void DetachAll();

    /* 0x18 */ int numChildren;
    /* 0x1C */ AnmObjTexPatRes **children;
};

class AnmObjTexPatOverride : public AnmObjTexPatNode {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d20AnmObjTexPatOverride)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjTexPatNode::IsDerivedFrom(type); }
    virtual ~AnmObjTexPatOverride() {}
};

class AnmObjTexPatRes : public AnmObjTexPat, public FrameCtrl {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d15AnmObjTexPatRes)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjTexPat::IsDerivedFrom(type); }
    virtual ~AnmObjTexPatRes() {}

    /* 0x18 FrameCtrl */
    /* 0x2C */ void *resource;
};

class AnmObjTexSrtRes;

class AnmObjTexSrt : public AnmObj {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d12AnmObjTexSrt)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObj::IsDerivedFrom(type); }
    virtual ~AnmObjTexSrt() {}
    virtual void Release();
    virtual const struct TexSrtAnmResult *GetResult(TexSrtAnmResult *result, u32 index) = 0;   /* 0x38 */
    virtual AnmObjTexSrtRes *Attach(int index, AnmObjTexSrtRes *res);   /* 0x3C */
    virtual AnmObjTexSrtRes *Detach(int index);                 /* 0x40 */
    virtual void DetachAll();                              /* 0x44 */
    bool TestExistence(u32 index) const { return !(binding[index] & (BINDING_UNDEFINED | BINDING_INVALID)); }
    bool TestDefined(u32 index) const { return !(binding[index] & BINDING_UNDEFINED); }

    /* 0x10 */ int numBinding;
    /* 0x14 */ u16 *binding;
};

class AnmObjTexSrtNode : public AnmObjTexSrt {
public:
    WB_G3D_TYPE(lbl_80265910)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjTexSrt::IsDerivedFrom(type); }
    virtual ~AnmObjTexSrtNode() { DetachAll(); }
    virtual void DetachAll();

    /* 0x18 */ int numChildren;
    /* 0x1C */ AnmObjTexSrtRes **children;
};

class AnmObjTexSrtOverride : public AnmObjTexSrtNode {
public:
    WB_G3D_TYPE(lbl_80265928)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjTexSrtNode::IsDerivedFrom(type); }
    virtual ~AnmObjTexSrtOverride() {}
};

class AnmObjTexSrtRes : public AnmObjTexSrt, public FrameCtrl {
public:
    WB_G3D_TYPE(lbl_80265948)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjTexSrt::IsDerivedFrom(type); }
    virtual ~AnmObjTexSrtRes() {}

    /* 0x18 FrameCtrl */
    /* 0x2C */ ResAnmTexSrt resource;
    /* 0x30 */ TexSrtAnmResult *resultCache;   /* one for each bound material, or NULL */
};

class AnmObjChrRes;

class AnmObjChr : public AnmObj {
public:
    WB_G3D_TYPE(lbl_80265960)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObj::IsDerivedFrom(type); }
    virtual ~AnmObjChr() {}
    virtual void Release();
    virtual const struct ChrAnmResult *GetResult(ChrAnmResult *result, u32 index) = 0;   /* 0x38 */
    virtual AnmObjChrRes *Attach(int index, AnmObjChrRes *res);   /* 0x3C */
    virtual AnmObjChrRes *Detach(int index);                 /* 0x40 */
    virtual void DetachAll();                              /* 0x44 */
    virtual void SetWeight(int index, f32 weight);         /* 0x48 */
    virtual f32 GetWeight(int index) const;                /* 0x4C */
    enum BindOption { BIND_ONE, BIND_PARTIAL };
    virtual void Bind(ResMdl mdl, u32 target, BindOption option) = 0;      /* 0x50 */
    virtual void Release(ResMdl mdl, u32 target, BindOption option) = 0;   /* 0x54 */
    bool TestExistence(u32 index) const { return !(binding[index] & (BINDING_UNDEFINED | BINDING_INVALID)); }
    bool TestDefined(u32 index) const { return !(binding[index] & BINDING_UNDEFINED); }

    /* 0x10 */ int numBinding;
    /* 0x14 */ u16 *binding;
};

class AnmObjChrNode : public AnmObjChr {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d13AnmObjChrNode)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjChr::IsDerivedFrom(type); }
    virtual ~AnmObjChrNode() { DetachAll(); }
    virtual void DetachAll();

    /* 0x18 */ int numChildren;
    /* 0x1C */ AnmObjChrRes **children;
};

class AnmObjChrBlend : public AnmObjChrNode {
public:
    WB_G3D_TYPE(lbl_80265984)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjChrNode::IsDerivedFrom(type); }
    virtual ~AnmObjChrBlend() {}

    /* 0x20 */ f32 *weights;
};

class AnmObjChrRes : public AnmObjChr, public FrameCtrl {
public:
    WB_G3D_TYPE(lbl_80265998)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjChr::IsDerivedFrom(type); }
    virtual ~AnmObjChrRes() {}

    /* 0x18 FrameCtrl */
    /* 0x2C */ void *resource;
};

class AnmObjShpRes;

class AnmObjShp : public AnmObj {
public:
    WB_G3D_TYPE(lbl_802659B0)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObj::IsDerivedFrom(type); }
    virtual ~AnmObjShp() {}
    virtual void Release();
    virtual const struct ShpAnmResult *GetResult(ShpAnmResult *result, u32 index) = 0;   /* 0x38 */
    virtual AnmObjShpRes *Attach(int index, AnmObjShpRes *res);   /* 0x3C */
    virtual AnmObjShpRes *Detach(int index);                 /* 0x40 */
    virtual void DetachAll();                              /* 0x44 */
    virtual void SetWeight(int index, f32 weight);         /* 0x48 */
    virtual f32 GetWeight(int index) const;                /* 0x4C */
    bool TestExistence(u32 index) const { return !(binding[index] & (BINDING_UNDEFINED | BINDING_INVALID)); }
    bool TestDefined(u32 index) const { return !(binding[index] & BINDING_UNDEFINED); }

    /* 0x10 */ int numBinding;
    /* 0x14 */ u16 *binding;
};

class AnmObjShpRes : public AnmObjShp, public FrameCtrl {
public:
    WB_G3D_TYPE(lbl_802659C0)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : AnmObjShp::IsDerivedFrom(type); }
    virtual ~AnmObjShpRes() {}

    /* 0x18 FrameCtrl */
    /* 0x2C */ void *resource;
};

/* ---------- scene objects ---------- */

struct AABB { /* size 0x18 */
    /* 0x00 */ f32 min[3];
    /* 0x0C */ f32 max[3];
};

class ScnObj : public G3dObj {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d6ScnObj)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : G3dObj::IsDerivedFrom(type); }
    virtual int ForEach(int (*func)(ScnObj *obj, void *info), void *info, bool postOrder) = 0;   /* 0x1C */
    virtual bool SetScnObjOption(u32 option, u32 value);                                         /* 0x20 */
    virtual bool GetScnObjOption(u32 option, u32 *value) const;                                  /* 0x24 */
    virtual f32 GetValueForSortOpa() const;                                                      /* 0x28 */
    virtual f32 GetValueForSortXlu() const;                                                      /* 0x2C */
    enum { OPTID_ENABLE_CULLING = 9 };

    /* 0x0C */ f32 mtx[3][3][4];                /* local, world, view */
    /* 0x9C */ AABB aabb[2];                    /* local, world */
    /* 0xCC */ u32 flags;
    /* 0xD0 */ u8 priorityOpa;
    /* 0xD1 */ u8 priorityXlu;
    /* 0xD4 */ void *callback;
    /* 0xD8 */ u8 callbackTiming;
    /* 0xDA */ u16 callbackTasks;
};
class ScnLeaf : public ScnObj {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d7ScnLeaf)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : ScnObj::IsDerivedFrom(type); }
};
class ScnGroup : public ScnObj {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d8ScnGroup)
    virtual bool IsDerivedFrom(TypeObj type) const { return type == GetTypeObjStatic() ? true : ScnObj::IsDerivedFrom(type); }
};
class ScnRoot : public ScnGroup {
public:
    WB_G3D_TYPE(nw4r_g3d_ScnRoot_typeObj)
};
class ScnLOD : public ScnGroup {
public:
    WB_G3D_TYPE(nw4r_g3d_ScnLOD_typeObj)
};
class ScnMdlSimple : public ScnLeaf {
public:
    WB_G3D_TYPE(TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple)
};

}
}

/* ---------- destructors ----------
 * The destructors of the classes above are empty, so a derived destructor is only a chain of null tests around the one of
 * G3dObj. inCharge > 0 would free the memory, but operator delete is empty for these classes. */
extern "C" void *__dt__Q34nw4r3g3d6G3dObjFv(nw4r::g3d::G3dObj *self, s16 inCharge);

static inline void AnmObj_Destruct(nw4r::g3d::AnmObj *self) {
    if (self != NULL) {
        __dt__Q34nw4r3g3d6G3dObjFv(self, 0);
    }
}
/* AnmObjVis, AnmObjMatClr, AnmObjTexPat, AnmObjTexSrt, AnmObjChr, AnmObjShp */
static inline void AnmObjKind_Destruct(nw4r::g3d::AnmObj *self) {
    if (self != NULL) {
        AnmObj_Destruct(self);
    }
}

/* ---------- nw4r::ut, text writer ---------- */

namespace nw4r {
namespace ut {

/* font resource; the glyph sheets and the width and code tables follow in the file */
struct FontTextureGlyph {
    /* 0x00 */ u8 cellWidth;
    /* 0x01 */ u8 cellHeight;
    /* 0x02 */ s8 baselinePos;
    /* 0x03 */ u8 maxCharWidth;
};
struct FontInformation {
    /* 0x00 */ u8 fontType;
    /* 0x01 */ s8 linefeed;
    /* 0x02 */ u16 alterCharIndex;
    /* 0x04 */ s8 defaultLeft;
    /* 0x05 */ u8 defaultGlyphWidth;
    /* 0x06 */ s8 defaultCharWidth;
    /* 0x07 */ u8 encoding;
    /* 0x08 */ FontTextureGlyph *glyph;
    /* 0x0C */ void *widthMap;
    /* 0x10 */ void *codeMap;
    /* 0x14 */ u8 height;
    /* 0x15 */ u8 width;
    /* 0x16 */ u8 ascent;
};
struct ResFontBase { /* size 0x1C */
    /* 0x00 */ const void *const *vtable;
    /* 0x04 */ s32 readerFunc[3];              /* pointer to the member function that reads one character */
    /* 0x10 */ void *resource;
    /* 0x14 */ FontInformation *info;
    /* 0x18 */ u16 lastCharCode;
    /* 0x1A */ u16 lastGlyphIndex;
};

struct Rect { /* size 0x10 */
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 right;
    /* 0x0C */ f32 bottom;

    Rect() : left(0.0f), top(0.0f), right(0.0f), bottom(0.0f) {}
    ~Rect() {}
    f32 GetWidth() const { return right - left; }
};

struct Color { /* size 4; copied byte by byte */
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;

    Color() {}
    ~Color() {}
};

struct Vec2 { /* size 8 */
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
};
struct Vec3 { /* size 0xC */
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
};

class CharWriter { /* size 0x4C */
public:
    CharWriter();
    ~CharWriter();

    f32 GetCursorX() const { return cursor.x; }
    f32 GetCursorY() const { return cursor.y; }
    void SetCursor(f32 x, f32 y) {
        cursor.x = x;
        cursor.y = y;
    }

    struct ColorMapping {
        /* 0x00 */ Color min;
        /* 0x04 */ Color max;
    };
    struct VertexColor {
        /* 0x00 */ Color leftUp;
        /* 0x04 */ Color rightUp;
        /* 0x08 */ Color leftDown;
        /* 0x0C */ Color rightDown;
    };
    struct TextColor {
        /* 0x00 */ Color start;
        /* 0x04 */ Color end;
        /* 0x08 */ s32 gradationMode;
    };
    struct TextureFilter {
        /* 0x00 */ s32 atSmall;
        /* 0x04 */ s32 atLarge;
    };

    /* 0x00 */ ColorMapping colorMapping;
    /* 0x08 */ VertexColor vertexColor;
    /* 0x18 */ TextColor textColor;
    /* 0x24 */ Vec2 scale;
    /* 0x2C */ Vec3 cursor;
    /* 0x38 */ TextureFilter filter;
    /* 0x40 */ u8 unk40[2];
    /* 0x42 */ u8 alpha;
    /* 0x43 */ bool isWidthFixed;
    /* 0x44 */ f32 fixedWidth;
    /* 0x48 */ const void *font;
};

/* handles the control characters (tab, line feed); only a virtual table */
template <typename T> struct TagProcessorBase {
    /* 0x00 */ const void *const *vtable;
};

template <typename T> class TextWriterBase : public CharWriter { /* size 0x64 */
public:
    ~TextWriterBase() {}

    void CalcStringRectImpl(Rect *rect, const T *str, int length);

    /* 0x4C */ f32 widthLimit;                 /* FLT_MAX = no limit */
    /* 0x50 */ f32 charSpace;
    /* 0x54 */ f32 lineSpace;
    /* 0x58 */ s32 tabWidth;                   /* in characters */
    /* 0x5C */ u32 drawFlag;                   /* alignment */
    /* 0x60 */ TagProcessorBase<T> *tagProcessor;

    static TagProcessorBase<T> mDefaultTagProcessor;
};

}
}
#endif

#endif /* WB_R4H_MP */
