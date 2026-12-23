/* lib/libs/nw4r_snd_snd_strmsound__8021046C.c: nw4r_snd_StrmSound_Shutdown. Belongs to lib/libs/nw4r_snd_snd_strmsound.c, kept apart because its declarations differ from its neighbours'. */
/* 8021046C size 0x9C likely: vtable 802A3460, StrmPlayer at +0x100 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Ends the stream and gives the sound object back to its manager. */
extern "C" void nw4r_snd_StrmSound_Shutdown(StrmSound* self) {
    OSMutex* mutex;
    SoundInstanceManager<StrmSound>* manager;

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
    self->~StrmSound();
    manager->mPool.FreeImpl(self);
    OSUnlockMutex(mutex);
}
