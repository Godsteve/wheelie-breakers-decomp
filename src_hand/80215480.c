/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called before memory from start to end is given free. Stops the sound when its data lies there. */
extern "C" void nw4r_snd_WsdPlayer_InvalidateData(WsdPlayer* self, const void* start, const void* end) {
    SoundThreadLock lock;

    if (self->mActiveFlag) {
        const void* wsdData = self->GetWsdDataAddress();
        if (start <= wsdData && wsdData <= end) {
            self->FinishPlayer();
        }
    }
    lock.Unlock();
}
