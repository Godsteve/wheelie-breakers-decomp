/* lib/libs/nw4r_snd_snd_mmlseqtrackallocator__80201344.c: nw4r_snd_MmlSeqTrackAllocator_FreeTrack. Belongs to lib/libs/nw4r_snd_snd_mmlseqtrackallocator.c, kept apart because its declarations differ from its neighbours'. */
/* 80201344 size 0x68 likely: vtable 802A3188 slot order */
#include "wb/libs.h"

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
