/* lib/libs/nw4r_snd_snd_wsdplayer__80215480.c: nw4r_snd_WsdPlayer_InvalidateData. Belongs to lib/libs/nw4r_snd_snd_wsdplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80215480 size 0x158 likely: vtable 802A3518, object order */
#include "wb/libs.h"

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
