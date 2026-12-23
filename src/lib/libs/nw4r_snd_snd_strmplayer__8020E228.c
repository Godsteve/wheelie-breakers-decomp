/* lib/libs/nw4r_snd_snd_strmplayer__8020E228.c: nw4r_snd_StrmPlayer_LoadHeader. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020E228 size 0x2C0 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* The library loads all streams through this one buffer. Its alignment also matters here for another reason: a
 * function that uses a variable with an alignment attribute is optimised less by the compiler. */
static u8 sLoadBuffer[StrmPlayer::LOAD_BUFFER_SIZE] __attribute__((aligned(32)));

inline bool IsAdpcm(const StrmPlayer* player) { return player->mStrmInfo.format == StrmPlayer::FORMAT_ADPCM; }

/* Reads the header of a stream file and prepares everything for playing it: the tracks, the decoder of every channel
 * and how many blocks have to be loaded before the sound can begin. This runs in the thread that loads files, so the
 * buffer is locked. Returns false if something could not be read. */
extern "C" bool nw4r_snd_StrmPlayer_LoadHeader(StrmPlayer* self, ut::FileStream* fileStream, StrmPlayer::StartOffsetType startType, int startOffset) {
    ut::AutoMutexLock lock(lbl_80393640); /* gives the buffer free again at every return */

    StrmFileLoader loader(*fileStream);
    if (!loader.LoadFileHeader(sLoadBuffer, sizeof(sLoadBuffer))) {
        return false;
    }
    if (!loader.ReadStrmInfo(&self->mStrmInfo)) {
        return false;
    }
    if (self->mChannelCount == 0) {
        /* the caller did not say how many channels it wants: take all */
        self->mChannelCount = ut::Min(loader.GetChannelCount(), (int)StrmPlayer::STRM_CHANNEL_MAX);
    }
    for (int i = 0; i < self->mTrackCount; i++) {
        if (!loader.ReadStrmTrackInfo(&self->mTracks[i].info, i)) {
            return false;
        }
    }

    if (IsAdpcm(self)) {
        for (int i = 0; i < self->mChannelCount; i++) {
            if (!loader.ReadAdpcmInfo(&self->mChannels[i].adpcmParam, &self->mChannels[i].loopParam, i)) {
                return false;
            }
        }
        if (startOffset != 0) {
            /* not from the beginning: the decoder needs the two samples that stand before the first block */
            int startSample;
            if (startType == StrmPlayer::START_OFFSET_TYPE_SAMPLE) {
                startSample = startOffset;
            } else if (startType == StrmPlayer::START_OFFSET_TYPE_MILLISEC) {
                startSample = startOffset * self->mStrmInfo.sampleRate / 1000;
            }
            int block = startSample / static_cast<s32>(self->mStrmInfo.blockSamples);
            u16 yn1[StrmPlayer::STRM_CHANNEL_MAX];
            u16 yn2[StrmPlayer::STRM_CHANNEL_MAX];
            if (!loader.ReadAdpcBlockData(yn1, yn2, block, self->mStrmInfo.numChannels)) {
                return false;
            }
            for (int i = 0; i < self->mStrmInfo.numChannels; i++) {
                self->mChannels[i].adpcmParam.yn1 = yn1[i];
                self->mChannels[i].adpcmParam.yn2 = yn2[i];
            }
        }
    }

    if (!self->SetupPlayer()) {
        return false;
    }

    /* every counted block must be loaded before the stream is ready */
    self->mPrepareCounter = 0;
    for (int i = 0; i < self->mBufferBlockCountBase; i++) {
        self->UpdateLoadingBlockIndex();
        self->mPrepareCounter++;
        if (self->mLoadFinishFlag) {
            break;
        }
    }
    if (self->mStrmInfo.numBlocks <= 2 && !self->mStrmInfo.loopFlag) {
        /* very short: the end is already in the buffer, silence must follow it */
        nw4r_snd_StrmPlayer_SetLoopEndToZeroBuffer(self, self->mStrmInfo.numBlocks - 1);
    }
    return true;
}
