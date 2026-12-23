/* lib/libs/nw4r_snd_snd_seqsound__802039AC.c: nw4r_snd_SeqSound_Prepare_fileStream. Belongs to lib/libs/nw4r_snd_snd_seqsound.c, kept apart because its declarations differ from its neighbours'. */
/* 802039AC size 0xF4 likely: vtable 802A3218, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Makes the sound ready with sequence data from a file. The data is loaded in the background; if that cannot
 * start, the sound is ended. */
extern "C" void nw4r_snd_SeqSound_Prepare_fileStream(SeqSound* self, ut::FileStream* fileStream, s32 seqOffset, SeqPlayer::OffsetType startType, int startOffset) {
    self->mFileStream = fileStream;
    self->mSeqOffset = seqOffset;
    self->mStartOffsetType = startType;
    self->mStartOffset = startOffset;

    if (!self->LoadData(nw4r_snd_SeqSound_NotifyLoadAsyncEndSeqData, self)) {
        self->Shutdown();
    }
}
