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
