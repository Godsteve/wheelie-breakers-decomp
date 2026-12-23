/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Constructor of a wave sound. Contains the player for it. */
extern "C" WaveSound* nw4r_snd_WaveSound_ctor(WaveSound* self, SoundInstanceManager<WaveSound>* manager, int priority, int ambientPriority) {
    nw4r_snd_BasicSound_ctor(self, priority, ambientPriority);
    SetVtable(self, nw4r_snd_WaveSound_vtable);
    nw4r_snd_WsdPlayer_ctor(&self->mWsdPlayer);
    self->mTempSpecialHandle = NULL;
    self->mManager = manager;
    self->mPreparedFlag = false;
    return self;
}
