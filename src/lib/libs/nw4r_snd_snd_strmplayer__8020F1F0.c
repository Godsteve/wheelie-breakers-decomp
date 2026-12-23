/* lib/libs/nw4r_snd_snd_strmplayer__8020F1F0.c: nw4r_snd_StrmPlayer_UpdatePlayingBlockIndex. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020F1F0 size 0x1FC likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called when the stream moves on to the next block. Updates the block numbers and prepares the voices for the
 * end of the buffer or of the data. */
extern "C" void nw4r_snd_StrmPlayer_UpdatePlayingBlockIndex(StrmPlayer* self) {
    self->mPlayingDataBlockIndex++;
    /* the music has reached its loop end and goes on at the loop start */
    if (self->mPlayingDataBlockIndex > self->mLastBlockIndex && self->mStrmInfo.loopFlag) {
        self->mPlayingDataBlockIndex = self->mLoopStartBlockIndex;
        if (self->mLoopCounter < 0x7FFFFFFF) {
            self->mLoopCounter++;
        }
        self->UpdateLoopAddress(0, self->mPlayingBufferBlockCount * self->mStrmInfo.blockSamples);
    }

    /* position in the ring buffer */
    self->mPlayingBufferBlockIndex++;
    if (self->mPlayingBufferBlockIndex >= self->mPlayingBufferBlockCount) {
        self->mPlayingBufferBlockIndex = 0;
        self->mPlayingBufferBlockCount = self->mLoadingBufferBlockCount;
        self->UpdateLoopAddress(0, self->mPlayingBufferBlockCount * self->mStrmInfo.blockSamples);
    }

    /* last block of the buffer: the decoder needs the values for the jump to its start */
    if (self->mPlayingBufferBlockIndex == self->mPlayingBufferBlockCount - 1) {
        if (!self->mSkipUpdateAdpcmLoop && self->mValidAdpcmLoop) {
            for (int i = 0; i < self->mTrackCount; i++) {
                StrmPlayer::StrmTrack& track = self->mTracks[i];
                if (!track.activeFlag) {
                    continue;
                }
                Voice* voice = track.voice;
                if (voice == NULL || voice->GetFormat() != AxVoice::FORMAT_ADPCM) {
                    continue;
                }

                ut::InterruptState lock = ut::LockInterrupts();
                for (int j = 0; j < track.info.channelCount; j++) {
                    AdpcmLoopParam loopParam;
                    loopParam.loop_pred_scale = self->ChannelOfTrack(track, j)->adpcmPredScale;
                    loopParam.loop_yn1 = 0;
                    loopParam.loop_yn2 = 0;
                    voice->SetAdpcmLoop(j, &loopParam);
                }
                voice->SetVoiceType(AxVoice::VOICE_TYPE_STREAM);
                lock.Unlock();
            }
        }
        self->mValidAdpcmLoop = false;
        self->mSkipUpdateAdpcmLoop = false;
    }

    /* the last block of the data comes next, and it can be shorter than the others */
    if (self->mPlayingDataBlockIndex == self->mLastBlockIndex - 1) {
        self->UpdateDataLoopAddress(self->mPlayingBufferBlockIndex + 1);
    }
}
