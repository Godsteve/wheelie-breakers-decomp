/* lib/libs/nw4r_snd_snd_mmlseqtrackallocator__802012DC.c: nw4r_snd_MmlSeqTrackAllocator_AllocTrack. Belongs to lib/libs/nw4r_snd_snd_mmlseqtrackallocator.c, kept apart because its declarations differ from its neighbours'. */
/* 802012DC size 0x68 likely: vtable 802A3188 slot order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" void* AllocImpl__Q44nw4r3snd6detail8PoolImplFv(PoolImpl* self);

/* Takes a sequence track from the pool and connects it to the player that asked for it.
 * Every track of this allocator uses the allocator's MML parser. Returns NULL when the pool is empty. */
extern "C" SeqTrack* nw4r_snd_MmlSeqTrackAllocator_AllocTrack(MmlSeqTrackAllocator* self, SeqPlayer* player) {
    MmlSeqTrack* track = AllocMmlSeqTrack(self->mTrackPool);
    if (track != NULL) {
        track->SetSeqPlayer(player);
        track->SetMmlParser(self->mParser);
    }
    return track;
}
