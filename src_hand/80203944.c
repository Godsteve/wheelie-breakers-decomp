/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Makes the sound ready to start with sequence data that is already in memory. It can start at a later
 * position. */
extern "C" void nw4r_snd_SeqSound_Prepare(SeqSound* self, const void* base, s32 seqOffset, SeqPlayer::OffsetType startType, int startOffset) {
    self->mSeqPlayer.SetSeqData(base, seqOffset);
    self->Skip(startType, startOffset);
    /* the library declares this flag volatile: the sound thread reads it */
    self->mPreparedFlag = true;
}
