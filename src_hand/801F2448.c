#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)
extern s32 MP_UsedFlag;
extern s32 MP_Error;

/* Opens or closes the game for new players. Only the setting changes; it is seen after the next beacon update.
 * Returns MP_RESULT_OK or an error. */
s32 MPSetEntryFlag(s32 open) {
    if (!MP_UsedFlag) {
        return MP_RESULT_NOT_INITIALIZED;
    }
    if (MP_Error) {
        return MP_RESULT_FATAL_ERROR;
    }
    WORK->config.entryFlag = open ? 1 : 0;
    return MP_RESULT_OK;
}
