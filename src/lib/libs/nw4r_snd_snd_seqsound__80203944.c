/* lib/libs/nw4r_snd_snd_seqsound__80203944.c: nw4r_snd_SeqSound_Prepare. Belongs to lib/libs/nw4r_snd_snd_seqsound.c, kept apart because its declarations differ from its neighbours'. */
/* 80203944 size 0x68 likely: vtable 802A3218, object order */
#include "wb/libs.h"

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
