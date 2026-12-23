/* lib/libs/revoex_mp_mp_beacon.c  0x801F4FC8-0x801F5574. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F4FC8 size 0xD4 likely: beacon handling, call structure */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

void *memset(void *dst, s32 value, u32 size);
void OSInitMessageQueue(OSMessageQueue *queue, void *messages, s32 count);
void OSInitMutex(OSMutex *mutex);
u32 MPiGetNewTgid(void);
u32 MPiGetNewBeaconPeriod(void);

/* Prepares the beacon, the packet that tells other consoles about this parent. Clears the game information and
 * the time history and fills in settings that were left open. */
s32 MP_InitBeacon(void) {
    OSInitMessageQueue(&WORK->beaconQueue, WORK->beaconMessages, 32);
    OSInitMutex(&WORK->beaconMutex);
    memset(&WORK->gameInfo, 0, sizeof(WORK->gameInfo));
    /* history for the shared clock */
    WORK->vtsf = 0;
    memset(WORK->tsfHistory, 0, sizeof(WORK->tsfHistory));
    WORK->tsfIndex = 0;
    WORK->tsfCount = 0;
    /* 0xFFFFFFFF and 0 mean "choose a value for me" */
    WORK->config.tgid = WORK->config.tgid == 0xFFFFFFFF ? MPiGetNewTgid() : WORK->config.tgid;
    WORK->config.beaconPeriod = WORK->config.beaconPeriod == 0 ? MPiGetNewBeaconPeriod() : WORK->config.beaconPeriod;
    return MP_RESULT_OK;
}

/* 801F509C size 0xBC likely: beacon handling, call structure */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

void *memset(void *dst, s32 value, u32 size);
s32 OSReceiveMessage(OSMessageQueue *queue, void *message, s32 flags);
void MP_FinishSendRequest(s32 result, MPSendRequest *request);

/* Cancels all waiting beacon updates and clears the beacon data. */
void MP_CleanupBeacon(void) {
    OSMessageQueue *queue;
    MPSendRequest *request;
    MPWork *work = WORK;

    if (work == NULL) {
        return;
    }
    queue = &work->beaconQueue;
    /* tell everyone who still waits for a beacon that it was canceled */
    while (OSReceiveMessage(queue, &request, OS_MESSAGE_NOBLOCK)) {
        MP_FinishSendRequest(MP_RESULT_CANCELED, request);
    }
    {
        MPWork *current = WORK;
        memset(current->beaconMessages, 0, sizeof(current->beaconMessages));
        memset(&current->gameInfo, 0, sizeof(current->gameInfo));
        current->vtsf = 0;
        memset(current->tsfHistory, 0, sizeof(current->tsfHistory));
        current->tsfIndex = 0;
        current->tsfCount = 0;
    }
}

/* 801F5158 size 0x48 guess: beacon handling, call structure */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

s32 OSReceiveMessage(OSMessageQueue *queue, void *message, s32 flags);
void MP_FinishSendRequest(s32 result, MPSendRequest *request);

/* Called when a beacon was sent. Finishes the oldest waiting beacon request successfully. */
void MP_BeaconDone(void) {
    MPSendRequest *request;

    if (OSReceiveMessage(&MP_Work->beaconQueue, &request, OS_MESSAGE_NOBLOCK)) {
        MP_FinishSendRequest(MP_RESULT_OK, request);
    }
}

/* 801F51A0 size 0x108 likely: beacon handling, call structure */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

#define WORK (*(MPWork **)&MP_Work)

void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

#define SWAP16(v) ((((v) >> 8) & 0x00FF) | (((v) << 8) & 0xFF00))
#define SWAP32(v) \
    ((((v) >> 24) & 0x000000FF) | (((v) >> 8) & 0x0000FF00) | (((v) << 8) & 0x00FF0000) | (((v) << 24) & 0xFF000000))

/* the numbers in the beacon are little-endian */
void MPiMakeGameInfo(MPGameInfo *gameInfo) {
    u32 tgid;
    u32 length;
    u32 attribute;

    length = WORK->config.userGameInfoLength;
    tgid = WORK->config.tgid;
    if (length > sizeof(gameInfo->userGameInfo)) {
        length = sizeof(gameInfo->userGameInfo);
    }
    attribute = 0;
    if (WORK->config.entryFlag) {
        attribute |= 1;
    }
    if (WORK->config.multiBootFlag) {
        attribute |= 2;
    }
    memset(gameInfo, 0, sizeof(*gameInfo));
    gameInfo->magic = 0x100;
    gameInfo->version = 1;
    gameInfo->platform = 8;
    gameInfo->ggid = SWAP32(WORK->config.ggid);
    gameInfo->tgid = SWAP16(tgid);
    gameInfo->userGameInfoLength = length;
    memcpy(gameInfo->userGameInfo, WORK->config.userGameInfo, length);
    gameInfo->attribute = attribute;
    gameInfo->parentMaxSize = SWAP16(WORK->config.parentMaxSize);
    gameInfo->childMaxSize = SWAP16(WORK->config.childMaxSize);
}

/* 801F52A8 size 0x80 likely: beacon handling, call structure */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
s32 MPiChangeBeacon(MPGameInfo *gameInfo);
void MPiMakeGameInfo(MPGameInfo *gameInfo);

/* Builds the game information again and passes it to the driver for the next beacons. Returns 0 or a negative
 * error. */
s32 MP_UpdateBeacon(void) {
    MPWork *work = MP_Work;
    OSMutex *mutex = &work->beaconMutex;
    MPGameInfo *gameInfo;
    s32 result;

    OSLockMutex(mutex);
    gameInfo = &work->gameInfo;
    /* can never happen, because this is an address inside the work area */
    if (gameInfo == NULL) {
        OSUnlockMutex(mutex);
        return MP_RESULT_NO_MEMORY;
    }
    MPiMakeGameInfo(gameInfo);
    result = MPiChangeBeacon(gameInfo);
    OSUnlockMutex(mutex);
    return result < 0 ? result : 0;
}

/* 801F5328 size 0x170 likely: beacon handling, call structure */
#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
OSTime OSGetTime(void);

/* keeps the last ten distances between the radio clock and the local clock (units of 64 microseconds) and uses the largest */
void MP_SyncVTSF(u16 tsf) {
    OSTime time;
    s32 index;
    u32 *countPointer;
    u32 *indexPointer;
    u32 next;
    u32 count;
    u16 *history;
    s32 enabled;
    s32 max;
    s32 min;
    u32 i;
    s32 shiftedMax;
    s32 shifted;
    s32 value;

    time = OSGetTime();
    enabled = OSDisableInterrupts();
    history = MP_Work->tsfHistory;
    indexPointer = &MP_Work->tsfIndex;
    countPointer = &MP_Work->tsfCount;
    next = *indexPointer;
    count = *countPointer;
    history[next] = tsf - (OSTicksToMicroseconds(time) >> 6);
    count++;
    index = next;
    if (count > 10) {
        count = 10;
    }
    *countPointer = count;
    next++;
    if (next >= 10) {
        next = 0;
    }
    *indexPointer = next;
    OSRestoreInterrupts(enabled);
    min = 0x7FFFFFFF;
    shiftedMax = -1;
    max = -1;
    for (i = 0; i < count; i++) {
        if (index < 0) {
            index += 10;
        }
        value = history[index];
        if (value < min) {
            min = value;
        }
        if (value > max) {
            max = value;
        }
        shifted = value + 0x8000;
        shifted = (u16)shifted;
        if (shifted > shiftedMax) {
            shiftedMax = shifted;
        }
        index--;
    }
    MP_Work->vtsf = max - min < 0x8000 ? (u16)max : (u16)(shiftedMax - 0x8000);
}

/* 801F5498 size 0xDC guess: beacon handling, call structure */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

OSTime OSGetTime(void);

/* start of the next frame on the radio clock in units of 64 microseconds */
u32 MP_UpdateVTSF(void) {
    MPWork *work = WORK;
    OSTime time = work->nextFrameTime;

    if (OSGetTime() > time) {
        time += OSMicrosecondsToTicks(16720);
    }
    return work->vtsf + (OSTicksToMicroseconds(time) >> 6);
}
