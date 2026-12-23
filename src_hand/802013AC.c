/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Creates the pool of tracks in the given memory and returns their number. */
extern "C" u32 nw4r_snd_MmlSeqTrackAllocator_Create(MmlSeqTrackAllocator* self, void* buffer, u32 size) {
    return self->mTrackPool.Create(buffer, size);
}
