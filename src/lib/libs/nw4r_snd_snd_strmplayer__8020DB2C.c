/* lib/libs/nw4r_snd_snd_strmplayer__8020DB2C.c: nw4r_snd_StrmPlayer_Start. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020DB2C size 0x398 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Starts a stream whose first blocks have been loaded. Takes the voices, tells them where the buffers are and
 * starts them. Returns false when it is not ready or no voices are free. */
extern "C" bool nw4r_snd_StrmPlayer_Start(StrmPlayer* self) {
    SoundThreadLock lock;

    if (!self->mPreparedFlag) {
        lock.Unlock();
        return false;
    }

    if (!self->mStartedFlag) {
        /* one voice for each track */
        if (!self->AllocVoices(self->mVoiceOutCount)) {
            self->GiveBackStreamBuffers();
            lock.Unlock();
            return false;
        }

        /* where to start: number of the block and position inside it */
        int blockIndex = 0;
        u32 blockOffset = 0;
        int loopCount = 0;
        if (!self->CalcStartOffset(&blockIndex, &blockOffset, &loopCount)) {
            lock.Unlock();
            return false;
        }
        self->mLoopCounter += loopCount;

        /* the voice plays the buffer in an endless loop, while new blocks replace the old ones */
        u32 loopBytes = self->mDataBlockSize * self->mPlayingBufferBlockCount;
        u32 loopEnd = AxVoice::GetSampleByByte(loopBytes, static_cast<AxVoice::Format>(self->mStrmInfo.format));

        for (int i = 0; i < self->mTrackCount; i++) {
            StrmPlayer::StrmTrack& track = self->mTracks[i];
            if (!track.activeFlag) {
                continue;
            }

            WaveData waveData;
            waveData.sampleFormat = static_cast<SampleFormat>(self->mStrmInfo.format);
            waveData.loopFlag = true;
            waveData.channelCount = track.info.channelCount;
            waveData.sampleRate = self->mStrmInfo.sampleRate;
            waveData.loopStart = 0;
            waveData.loopEnd = loopEnd;
            for (int j = 0; j < track.info.channelCount; j++) {
                ChannelParam& param = waveData.channelParam[j];
                StrmPlayer::StrmChannel* channel = self->ChannelOfTrack(track, j);
                if (channel != NULL) {
                    /* buffer and decoder values of each channel */
                    param.dataAddr = channel->bufferAddress;
                    param.adpcmInfo.param = channel->adpcmParam;
                    param.adpcmInfo.loopParam = channel->loopParam;
                    /* the first byte of ADPCM data holds predictor and scale */
                    param.adpcmInfo.param.pred_scale = *static_cast<u8*>(channel->bufferAddress);
                }
            }

            ut::InterruptState interruptLock2 = ut::LockInterrupts();
            if (track.voice != NULL) {
                track.voice->Setup(waveData, blockOffset);
                track.voice->SetVoiceType(AxVoice::VOICE_TYPE_STREAM);
                track.voice->Start();
            }
            interruptLock2.Unlock();
        }

        /* the end of the data is near, so its address must be set now */
        if (blockIndex == self->mStrmInfo.numBlocks - 2) {
            self->UpdateDataLoopAddress(1);
        } else if (blockIndex == self->mStrmInfo.numBlocks - 1) {
            self->UpdateDataLoopAddress(0);
        }
        self->UpdatePauseStatus();
        self->mStartedFlag = true;
    }
    lock.Unlock();
    return true;
}
