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
