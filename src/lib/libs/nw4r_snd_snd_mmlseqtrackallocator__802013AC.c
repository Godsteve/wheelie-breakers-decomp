/* lib/libs/nw4r_snd_snd_mmlseqtrackallocator__802013AC.c: nw4r_snd_MmlSeqTrackAllocator_Create. Belongs to lib/libs/nw4r_snd_snd_mmlseqtrackallocator.c, kept apart because its declarations differ from its neighbours'. */
/* 802013AC size 0xC likely: vtable 802A3188 slot order */
#include "wb/libs.h"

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
