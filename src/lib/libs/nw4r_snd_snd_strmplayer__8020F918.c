/* lib/libs/nw4r_snd_snd_strmplayer__8020F918.c: nw4r_snd_StrmPlayer_CalcStartOffset. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020F918 size 0x10C likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Converts the start position into a block number and an offset in samples. A position behind the end of a
 * looped stream is moved back into the loop; loopCount tells by how many rounds. Returns false when the
 * position is not possible. */
extern "C" bool nw4r_snd_StrmPlayer_CalcStartOffset(StrmPlayer* self, int* blockIndex, u32* blockOffset, int* loopCount) {
    if (self->mStrmInfo.blockSamples == 0) {
        return false;
    }

    int startSample;
    /* position in samples */
    if (self->mStartOffsetType == StrmPlayer::START_OFFSET_TYPE_SAMPLE) {
        startSample = self->mStartOffset;
    } else if (self->mStartOffsetType == StrmPlayer::START_OFFSET_TYPE_MILLISEC) {
        startSample = static_cast<s64>(self->mStartOffset) * self->mStrmInfo.sampleRate / 1000;
    }

    /* behind the end of the data? */
    *loopCount = 0;
    if (startSample >= self->mStrmInfo.loopEnd) {
        if (self->mStrmInfo.loopFlag) {
            int loopStart = self->mStrmInfo.loopStart;
            int loopEnd = self->mStrmInfo.loopEnd;
            int loopLength = loopEnd - loopStart;
            int startOffset2 = startSample - loopEnd;
            *loopCount = startOffset2 / loopLength + 1;
            startSample = loopStart + startOffset2 % loopLength;
        } else {
            return false;
        }
    }

    *blockIndex = startSample / static_cast<int>(self->mStrmInfo.blockSamples);
    *blockOffset = startSample % self->mStrmInfo.blockSamples;
    return true;
}
