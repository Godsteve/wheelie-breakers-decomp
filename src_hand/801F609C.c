/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
void* memset(void* dst, int value, u32 size);
void DCFlushRange(void* address, u32 size);
typedef void (*AXAuxCallback)(void* chans, void* context);
void AXGetAuxACallback(AXAuxCallback* callback, void** context);
void AXGetAuxBCallback(AXAuxCallback* callback, void** context);
void AXGetAuxCCallback(AXAuxCallback* callback, void** context);
void AXRegisterAuxACallback(AXAuxCallback callback, void* context);
void AXRegisterAuxBCallback(AXAuxCallback callback, void* context);
void AXRegisterAuxCCallback(AXAuxCallback callback, void* context);
typedef void (*AXOutCallback)();
AXOutCallback AXRegisterCallback(AXOutCallback callback);
}
/* Prepares the connection to the DSP audio library once. Creates a silent buffer, replaces the effect callbacks
 * and registers the callback for each audio frame. */
void AxManager::Init() {
    if (mInitialized) {
        return;
    }

    /* silence for voices that have finished; the DSP reads main memory, so the cache is written back */
    memset(sZeroBuffer, 0, sizeof(sZeroBuffer));
    DCFlushRange(sZeroBuffer, sizeof(sZeroBuffer));
    mZeroBufferAddress = sZeroBuffer;

    ut::InterruptLock lock;
    /* remember the effect callbacks of others, then switch them off */
    AXGetAuxACallback(&mAuxCallback[AUX_A], &mAuxCallbackContext[AUX_A]);
    AXGetAuxBCallback(&mAuxCallback[AUX_B], &mAuxCallbackContext[AUX_B]);
    AXGetAuxCCallback(&mAuxCallback[AUX_C], &mAuxCallbackContext[AUX_C]);
    AXRegisterAuxACallback(NULL, NULL);
    AXRegisterAuxBCallback(NULL, NULL);
    AXRegisterAuxCCallback(NULL, NULL);
    /* the old frame callback is kept */
    mNextAxRegisterCallback = AXRegisterCallback(AxCallbackFunc);
    mInitialized = true;
    lock.Unlock();
}
