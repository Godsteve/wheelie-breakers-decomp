/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Gives a track back to the pool. */
extern "C" void nw4r_snd_MmlSeqTrackAllocator_FreeTrack(MmlSeqTrackAllocator* self, SeqTrack* track) {
    track->SetSeqPlayer(NULL);
    self->mTrackPool.Free(static_cast<MmlSeqTrack*>(track));
}
