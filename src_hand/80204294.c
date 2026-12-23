/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Closes the track. Notes that still play fade out by themselves. */
extern "C" void nw4r_snd_SeqTrack_Close(SeqTrack* self) {
    SoundThreadLock lock;

    self->ReleaseAllChannelInline(-1);
    self->FreeAllChannelInline();
    self->mOpenFlag = false;
    lock.Unlock();
}
