/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Ends the wave sound and gives the sound object back to its manager. */
extern "C" void nw4r_snd_WaveSound_Shutdown(WaveSound* self) {
    OSMutex* mutex;
    SoundInstanceManager<WaveSound>* manager;

    nw4r_snd_BasicSound_Shutdown(self);
    manager = self->mManager;
    mutex = &manager->mMutex;
    OSLockMutex(mutex);
    if (manager->mPriorityList.IsEmpty()) {
        OSUnlockMutex(mutex);
        return;
    }
    /* destroy the object and return its memory */
    manager->mPriorityList.Erase(self);
    self->~WaveSound();
    manager->mPool.FreeImpl(self);
    OSUnlockMutex(mutex);
}
