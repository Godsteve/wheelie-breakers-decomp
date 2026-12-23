#include "types.h"
#include "m2c_macros.h"
/* Libraries at 0x80004000-0x80006500 and 0x80124C00-0x80184000: RVL SDK, MSL C, C++ runtime, TRK.
 * Offsets come from the disassembly. unkXX arrays are gaps nobody has explained yet.
 * u8 u16 u32 s8 s16 s32 f32 f64 are defined elsewhere. Pointers are 4 bytes.
 * 64 bit times are written as two words (Hi, Lo). */
#ifndef DOCS_STRUCTS_SDK_H
#define DOCS_STRUCTS_SDK_H

typedef struct OSContext OSContext;
typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct OSThreadLink OSThreadLink;
typedef struct OSMutex OSMutex;
typedef struct OSAlarm OSAlarm;
typedef struct OSHeapCell OSHeapCell;
typedef struct DVDCommandBlock DVDCommandBlock;
typedef struct DVDFileInfo DVDFileInfo;
typedef struct DVDDir DVDDir;
typedef struct AXVPB AXVPB;
typedef struct DSPTaskInfo DSPTaskInfo;
typedef struct MEMiHeapHead MEMiHeapHead;
typedef struct MEMAllocator MEMAllocator;
typedef struct WUDDevInfo WUDDevInfo;
typedef struct WUDDevInfoLink WUDDevInfoLink;

/* ---- OS ---- */
struct OSThreadQueue {
    OSThread *head;               /* 0x00 */
    OSThread *tail;               /* 0x04 */
};                                /* size 0x8 */

struct OSThreadLink {
    OSThread *next;               /* 0x00 */
    OSThread *prev;               /* 0x04 */
};                                /* size 0x8 */

struct OSContext {
    u32 gpr[32];                  /* 0x000 */
    u32 cr;                       /* 0x080 */
    u32 lr;                       /* 0x084 */
    u32 ctr;                      /* 0x088 */
    u32 xer;                      /* 0x08C */
    f64 fpr[32];                  /* 0x090 */
    u32 fpscrPad;                 /* 0x190 */
    u32 fpscr;                    /* 0x194 */
    u32 srr0;                     /* 0x198 */
    u32 srr1;                     /* 0x19C */
    u16 mode;                     /* 0x1A0 */
    u16 state;                    /* 0x1A2 bit 0: FPU state saved */
    u32 gqr[8];                   /* 0x1A4 */
    u32 psfPad;                   /* 0x1C4 */
    f64 psf[32];                  /* 0x1C8 paired single second halves */
};                                /* size 0x2C8 */

struct OSThread {
    OSContext context;            /* 0x000 */
    u16 state;                    /* 0x2C8 1 = ready */
    u16 attr;                     /* 0x2CA bit 0: detached */
    s32 suspend;                  /* 0x2CC */
    s32 priority;                 /* 0x2D0 */
    s32 base;                     /* 0x2D4 */
    void *val;                    /* 0x2D8 exit value */
    OSThreadQueue *queue;         /* 0x2DC */
    OSThreadLink link;            /* 0x2E0 */
    OSThreadQueue queueJoin;      /* 0x2E8 */
    OSMutex *mutex;               /* 0x2F0 */
    OSMutex *queueMutexHead;      /* 0x2F4 */
    OSMutex *queueMutexTail;      /* 0x2F8 */
    OSThreadLink linkActive;      /* 0x2FC */
    u8 *stackBase;                /* 0x304 */
    u32 *stackEnd;                /* 0x308 holds 0xDEADBABE */
    s32 error;                    /* 0x30C */
    void *specific[2];            /* 0x310 */
};                                /* size 0x318 */

struct OSMutex {
    OSThreadQueue queue;          /* 0x00 */
    OSThread *thread;             /* 0x08 owner */
    s32 count;                    /* 0x0C */
    OSMutex *next;                /* 0x10 */
    OSMutex *prev;                /* 0x14 */
};                                /* size 0x18 */

typedef struct OSSemaphore {
    s32 count;                    /* 0x00 */
    OSThreadQueue queue;          /* 0x04 */
} OSSemaphore;                    /* size 0xC */

typedef struct OSMessageQueue {
    OSThreadQueue queueSend;      /* 0x00 */
    OSThreadQueue queueReceive;   /* 0x08 */
    void **msgArray;              /* 0x10 */
    s32 msgCount;                 /* 0x14 */
    s32 firstIndex;               /* 0x18 */
    s32 usedCount;                /* 0x1C */
} OSMessageQueue;                 /* size 0x20 */

struct OSAlarm {
    void (*handler)(OSAlarm *alarm, OSContext *context); /* 0x00 */
    u32 tag;                      /* 0x04 */
    u32 fireHi;                   /* 0x08 */
    u32 fireLo;                   /* 0x0C */
    OSAlarm *prev;                /* 0x10 */
    OSAlarm *next;                /* 0x14 */
    u32 periodHi;                 /* 0x18 */
    u32 periodLo;                 /* 0x1C */
    u32 startHi;                  /* 0x20 */
    u32 startLo;                  /* 0x24 */
    void *userData;               /* 0x28 */
    u32 unk2C;                    /* 0x2C */
};                                /* size 0x30 */

struct OSHeapCell {               /* 0x20 byte header in front of each block */
    OSHeapCell *prev;             /* 0x00 */
    OSHeapCell *next;             /* 0x04 */
    s32 size;                     /* 0x08 */
};                                /* size 0xC, padded to 0x20 */

typedef struct OSHeapDesc {
    s32 size;                     /* 0x00 negative = slot is free */
    OSHeapCell *freeList;         /* 0x04 */
    OSHeapCell *allocated;        /* 0x08 */
} OSHeapDesc;                     /* size 0xC */

/* ---- DVD ---- */
struct DVDCommandBlock {
    DVDCommandBlock *next;        /* 0x00 */
    DVDCommandBlock *prev;        /* 0x04 */
    u32 command;                  /* 0x08 1 = read */
    s32 state;                    /* 0x0C 2 = waiting */
    u32 offset;                   /* 0x10 in 4 byte units */
    u32 length;                   /* 0x14 */
    void *addr;                   /* 0x18 */
    u32 unk1C;                    /* 0x1C */
    u32 transferredSize;          /* 0x20 */
    void *id;                     /* 0x24 */
    void (*callback)(s32 result, DVDCommandBlock *block); /* 0x28 */
    void *userData;               /* 0x2C */
};                                /* size 0x30 */

struct DVDFileInfo {
    DVDCommandBlock cb;           /* 0x00 */
    u32 startAddr;                /* 0x30 in 4 byte units */
    u32 length;                   /* 0x34 */
    void (*callback)(s32 result, DVDFileInfo *info); /* 0x38 */
};                                /* size 0x3C */

struct DVDDir {
    u32 entryNum;                 /* 0x00 */
    u32 location;                 /* 0x04 */
    u32 next;                     /* 0x08 */
};                                /* size 0xC */

/* ---- AX ---- */
struct AXVPB {
    AXVPB *next;                  /* 0x00 */
    AXVPB *prev;                  /* 0x04 */
    AXVPB *next1;                 /* 0x08 callback list */
    u32 priority;                 /* 0x0C */
    void (*callback)(void *voice); /* 0x10 */
    u32 userContext;              /* 0x14 */
    u32 index;                    /* 0x18 */
    u32 sync;                     /* 0x1C flags read by __AXServiceVPB, 4 = state */
    u32 depop;                    /* 0x20 */
    u8 unk24[0x14];               /* 0x24 */
    u16 state;                    /* 0x38 1 = run */
    u8 unk3A[0x5C];               /* 0x3A */
    u16 loopFlag;                 /* 0x96 */
    u16 format;                   /* 0x98 0 ADPCM, 10 PCM16, 25 PCM8 */
    u16 loopAddressHi;            /* 0x9A */
    u16 loopAddressLo;            /* 0x9C */
    u16 endAddressHi;             /* 0x9E */
    u16 endAddressLo;             /* 0xA0 */
    u16 currentAddressHi;         /* 0xA2 */
    u16 currentAddressLo;         /* 0xA4 */
    u16 adpcmCoefs[16];           /* 0xA6 */
    u16 adpcmGain;                /* 0xC6 0x0800 for PCM16, 0x0100 for PCM8 */
    u16 adpcmState[3];            /* 0xC8 */
};                                /* size not known, the block goes on */

typedef struct AXFX_REVERBHI_EXP {
    u8 unk0[0x10C];               /* 0x000 delay lines of 3 channels */
    u32 active;                   /* 0x10C */
    u32 earlyMode;                /* 0x110 */
    f32 preDelayTimeMax;          /* 0x114 */
    f32 preDelayTime;             /* 0x118 */
    u32 fusedMode;                /* 0x11C */
    f32 fusedTime;                /* 0x120 */
    f32 coloration;               /* 0x124 */
    f32 damping;                  /* 0x128 */
    f32 crosstalk;                /* 0x12C */
    f32 earlyGain;                /* 0x130 */
    f32 fusedGain;                /* 0x134 */
    void *busIn;                  /* 0x138 */
} AXFX_REVERBHI_EXP;              /* size not known */

/* ---- DSP ---- */
struct DSPTaskInfo {
    u32 state;                    /* 0x00 0 init, 1 run */
    u32 priority;                 /* 0x04 lower is first */
    u32 flags;                    /* 0x08 */
    u8 unkC[0x2C];                /* 0x0C code, memory and callback fields */
    DSPTaskInfo *next;            /* 0x38 */
    DSPTaskInfo *prev;            /* 0x3C */
};                                /* size not known */

/* ---- GX ---- */
typedef struct GXTexObj {
    u32 mode0;                    /* 0x00 wrap 0-3, filters 4-7 */
    u32 mode1;                    /* 0x04 LOD range */
    u32 image0;                   /* 0x08 width-1 0-9, height-1 10-19 */
    u32 image3;                   /* 0x0C address */
    void *userData;               /* 0x10 */
    u32 fmt;                      /* 0x14 */
    u32 tlutName;                 /* 0x18 */
    u16 loadCnt;                  /* 0x1C */
    u8 loadFmt;                   /* 0x1E */
    u8 flags;                     /* 0x1F bit 0: mipmap */
} GXTexObj;                       /* size 0x20 */

typedef struct GXLightObj {
    u32 reserved[3];              /* 0x00 */
    u32 color;                    /* 0x0C */
    f32 a[3];                     /* 0x10 angle attenuation */
    f32 k[3];                     /* 0x1C distance attenuation */
    f32 pos[3];                   /* 0x28 */
    f32 dir[3];                   /* 0x34 stored negated */
} GXLightObj;                     /* size 0x40 */

/* ---- MEM ---- */
typedef struct MEMList {
    void *headObject;             /* 0x00 */
    void *tailObject;             /* 0x04 */
    u16 numObjects;               /* 0x08 */
    u16 offset;                   /* 0x0A offset of the link inside the object */
} MEMList;                        /* size 0xC */

struct MEMiHeapHead {
    u32 signature;                /* 0x00 EXPH or FRMH */
    void *prevItem;               /* 0x04 */
    void *nextItem;               /* 0x08 */
    MEMList childList;            /* 0x0C */
    void *heapStart;              /* 0x18 */
    void *heapEnd;                /* 0x1C */
    OSMutex mutex;                /* 0x20 */
    u32 attribute;                /* 0x38 low byte: option flags */
};                                /* size 0x3C */

typedef struct MEMAllocatorFunc {
    void *(*pfAlloc)(MEMAllocator *allocator, u32 size); /* 0x00 */
    void (*pfFree)(MEMAllocator *allocator, void *block); /* 0x04 */
} MEMAllocatorFunc;               /* size 0x8 */

struct MEMAllocator {
    MEMAllocatorFunc *pFunc;      /* 0x00 */
    void *pHeap;                  /* 0x04 */
    u32 heapParam1;               /* 0x08 alignment */
    u32 heapParam2;               /* 0x0C */
};                                /* size 0x10 */

/* ---- TRK ---- */
typedef struct TRKBuffer {
    u32 mutex;                    /* 0x000 */
    s32 isInUse;                  /* 0x004 */
    u32 length;                   /* 0x008 */
    u32 position;                 /* 0x00C */
    u8 data[0x880];               /* 0x010 */
} TRKBuffer;                      /* size 0x890 */

typedef struct TRKEvent {
    s32 eventType;                /* 0x0 */
    u32 eventID;                  /* 0x4 */
    s32 msgBufID;                 /* 0x8 -1 = none */
} TRKEvent;                       /* size 0xC */

typedef struct TRKEventQueue {
    u32 mutex;                    /* 0x00 */
    s32 count;                    /* 0x04 at most 2 */
    s32 next;                     /* 0x08 */
    TRKEvent events[2];           /* 0x0C */
    u32 eventID;                  /* 0x24 starts again at 0x100 */
} TRKEventQueue;                  /* size 0x28 */

/* ---- WPAD ---- */
typedef struct WPADCmdQueue {
    s8 readIndex;                  /* 0x0 */
    s8 writeIndex;                   /* 0x1 */
    u8 unk2[2];                   /* 0x2 */
    void *cmds;                   /* 0x4 entries of 0x30 bytes */
    u32 length;                   /* 0x8 */
} WPADCmdQueue;                   /* size 0xC */

typedef struct RemoteCommand {
    u32 reportId;                 /* 0x00 0x11 LED, 0x12 format, 0x15 info, 0x16 write, 0x17 read, 0x18 sound */
    u8 data[0x16];                /* 0x04 */
    u16 dataLength;               /* 0x1A */
    void *dst;                    /* 0x1C read target */
    u16 readLength;               /* 0x20 */
    u8 unk22[2];                  /* 0x22 */
    u32 readAddress;              /* 0x24 */
    u8 unk28[4];                  /* 0x28 */
    void (*callback)(s32 chan, s32 result); /* 0x2C */
} RemoteCommand;                        /* size 0x30 */

typedef struct WPADControlBlock {
    u32 gameDataTimeHi;           /* 0x000 game data header sent by WPADWriteGameData */
    u32 gameDataTimeLo;           /* 0x004 */
    u16 gameTitle[17];            /* 0x008 */
    u8 gameCode[4];               /* 0x02A */
    u8 gameType;                  /* 0x02E */
    u8 gameChecksum;              /* 0x02F */
    u8 unk30[8];                  /* 0x030 */
    s32 gameDataResult1;          /* 0x038 result of the first copy */
    s32 gameDataResult2;          /* 0x03C result of the second copy */
    u8 lastStatus[0x60];          /* 0x040 compared for changes */
    u8 status[2][0x60];           /* 0x0A0 double buffer, index at 0x8C8 */
    WPADCmdQueue stdQueue;        /* 0x160 */
    u8 unk16C[0x480];             /* 0x16C */
    WPADCmdQueue extQueue;        /* 0x5EC */
    u8 unk5F8[0x240];             /* 0x5F8 */
    s32 dpdEnabled;               /* 0x838 */
    s32 speakerEnabled;           /* 0x83C */
    s32 extAttached;              /* 0x840 */
    u8 unk844[0x30];              /* 0x844 */
    s16 coreAcc0G[3];             /* 0x874 */
    s16 coreAcc1G[3];             /* 0x87A */
    u8 unk880[0xE];               /* 0x880 */
    s16 fsAcc0G[3];               /* 0x88E */
    s16 fsAcc1G[3];               /* 0x894 */
    u8 unk89A[6];                 /* 0x89A */
    void *extensionCallback;      /* 0x8A0 */
    void *connectCallback;        /* 0x8A4 */
    void *samplingCallback;       /* 0x8A8 */
    void *samplingBuf;            /* 0x8AC */
    u32 samplingIndex;            /* 0x8B0 */
    u32 samplingLength;           /* 0x8B4 */
    u32 dataFormat;               /* 0x8B8 0-2 core, 3-5 nunchuk, 6-8 classic */
    s32 error;                    /* 0x8BC -1 = no controller */
    u8 disconnecting;             /* 0x8C0 */
    u8 devType;                   /* 0x8C1 0xFD = not found */
    u8 devMode;                   /* 0x8C2 */
    u8 devHandle;                 /* 0x8C3 HID handle */
    u8 unk8C4[4];                 /* 0x8C4 */
    u8 statusIndex;               /* 0x8C8 */
    u8 unk8C9[2];                 /* 0x8C9 */
    u8 dpdMode;                   /* 0x8CB */
    u8 dpdModePending;            /* 0x8CC */
    u8 radioBad;                  /* 0x8CD */
    u8 radioGoodCount;            /* 0x8CE */
    u8 unk8CF;                    /* 0x8CF */
    s32 motorChanged;             /* 0x8D0 */
    s32 motorOn;                  /* 0x8D4 */
    u8 unk8D8[4];                 /* 0x8D8 */
    s32 used;                     /* 0x8DC setup finished */
    s32 handshakeFinished;        /* 0x8E0 */
    u8 unk8E4[0x9F];              /* 0x8E4 */
    u8 radioSensitivity;          /* 0x983 percent */
    u16 receivedReports;          /* 0x984 */
    u8 sleeping;                  /* 0x986 */
    u8 unk987;                    /* 0x987 */
    void *infoCallback;           /* 0x988 */
    u8 infoBusy;                  /* 0x98C */
    u8 extState;                  /* 0x98D */
    u8 reportContinuous;          /* 0x98E passed to WPADiSendSetReportType */
} WPADControlBlock;               /* size not known */

typedef struct WPADMemState {
    u32 busy;                     /* 0x00 */
    void *src;                    /* 0x04 */
    u16 remaining;                /* 0x08 */
    u8 unkA[2];                   /* 0x0A */
    u32 address;                  /* 0x0C */
    void *callback;               /* 0x10 */
} WPADMemState;                   /* size 0x14 */

/* ---- WUD ---- */
struct WUDDevInfo {
    u8 scData[0x40];              /* 0x00 the part kept in BT.DINF */
    u8 bdAddr[6];                 /* 0x40 */
    u8 unk46[0x13];               /* 0x46 */
    u8 state;                     /* 0x59 0 empty, 1 known, above 1 connected */
    u8 unk5A[2];                  /* 0x5A */
    u8 unk5C;                     /* 0x5C step of the start work */
    u8 unk5D[3];                  /* 0x5D */
};                                /* size 0x60 */

struct WUDDevInfoLink {
    WUDDevInfo *info;             /* 0x0 */
    WUDDevInfoLink *prev;         /* 0x4 */
    WUDDevInfoLink *next;         /* 0x8 */
};                                /* size 0xC */

typedef struct WUDControlBlock {
    u32 unk0;                     /* 0x000 */
    void *syncDeviceCallback;     /* 0x004 */
    void *deleteCallback;         /* 0x008 */
    u8 syncState;                 /* 0x00C */
    u8 deleteState;               /* 0x00D */
    u8 unkE;                      /* 0x00E second state of the stack start work */
    u8 stackState;                /* 0x00F */
    u8 initState;                 /* 0x010 */
    u8 shutdownState;             /* 0x011 */
    u8 stdDeviceCount;            /* 0x012 */
    u8 unk13;                     /* 0x013 */
    WUDDevInfoLink *smpHead;      /* 0x014 */
    WUDDevInfoLink *smpTail;      /* 0x018 */
    WUDDevInfoLink smpLinks[6];   /* 0x01C */
    WUDDevInfoLink *stdHead;      /* 0x064 */
    WUDDevInfoLink *stdTail;      /* 0x068 */
    WUDDevInfoLink stdLinks[10];  /* 0x06C */
    WUDDevInfo stdInfo[10];       /* 0x0E4 */
    WUDDevInfo smpInfo[6];        /* 0x4A4 */
    u8 unk6E4[6];                 /* 0x6E4 */
    u8 connectable;               /* 0x6EA */
    u8 discoverable;              /* 0x6EB */
    void *hidRecvCallback;        /* 0x6EC */
    void *hidConnCallback;        /* 0x6F0 */
    void *allocFunc;              /* 0x6F4 */
    void *freeFunc;               /* 0x6F8 */
    u8 unk6FC[0xC];               /* 0x6FC */
    s8 libStatus;                 /* 0x708 3 = ready */
    u8 unk709;                    /* 0x709 */
    u8 dmId;                      /* 0x70A */
    u8 unk70B[5];                 /* 0x70B */
    OSAlarm alarm;                /* 0x710 */
    u8 unk740[4];                 /* 0x740 */
    u16 bufferOut;                /* 0x744 */
    u16 bufferIn;                 /* 0x746 */
    s16 waitCount;                /* 0x748 */
    u8 unk74A[6];                 /* 0x74A */
} WUDControlBlock;                /* size 0x750 */

#endif
