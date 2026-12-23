/* lib/libs/nw4r_snd_snd_strmplayer__8020F3EC.c: nw4r_snd_StrmPlayer_UpdateDataLoopAddress. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020F3EC size 0x15C likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Prepares the end of the data in block endBlock of the ring buffer. A looped stream jumps to the next block,
 * any other stream runs into silence. */
extern "C" void nw4r_snd_StrmPlayer_UpdateDataLoopAddress(StrmPlayer* self, int endBlock) {
    if (self->mStrmInfo.loopFlag) {
        /* the block after the last one holds the start of the loop */
        int startBlock = endBlock + 1;
        if (startBlock >= self->mPlayingBufferBlockCount) {
            startBlock -= self->mPlayingBufferBlockCount;
        }

        ut::InterruptLock lock;
        self->UpdateLoopAddress(startBlock * self->mStrmInfo.blockSamples, self->mStrmInfo.lastBlockSamples + endBlock * self->mStrmInfo.blockSamples);

        /* ADPCM needs the decoder state of the loop start */
        if (self->mStrmInfo.format == StrmPlayer::FORMAT_ADPCM) {
            for (int i = 0; i < self->mTrackCount; i++) {
                StrmPlayer::StrmTrack& track = self->mTracks[i];
                if (!track.activeFlag) {
                    continue;
                }
                Voice* voice = track.voice;
                if (voice == NULL || voice->GetFormat() != AxVoice::FORMAT_ADPCM) {
                    continue;
                }
                voice->SetVoiceType(AxVoice::VOICE_TYPE_NORMAL);
                for (int j = 0; j < track.info.channelCount; j++) {
                    voice->SetAdpcmLoop(j, &self->ChannelOfTrack(track, j)->loopParam);
                }
            }
            /* this jump also leads to the start of the buffer, so its own update is skipped */
            if (endBlock == self->mPlayingBufferBlockCount - 1) {
                self->mSkipUpdateAdpcmLoop = true;
            }
        }
        lock.Unlock();
    } else {
        self->SetLoopEndToZeroBuffer(endBlock);
    }
}
