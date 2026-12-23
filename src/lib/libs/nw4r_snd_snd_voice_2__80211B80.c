/* lib/libs/nw4r_snd_snd_voice_2__80211B80.c: nw4r_snd_Voice_Setup. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80211B80 size 0x278 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Loads sound data into all DSP voices. offset is the sample at which playing starts. */
extern "C" void nw4r_snd_Voice_Setup(Voice* self, const WaveData& data, u32 offset) {
    int sampleRate = data.sampleRate;

    for (int i = 0; i < self->mChannelCount; i++) {
        if (self->mAxVoice[i][0] == NULL) {
            continue;
        }

        void* dataAddr = data.channelParam[i].dataAddr;
        const AdpcmLoopParam& loopParam = data.channelParam[i].adpcmInfo.loopParam;

        AdpcmParam param;
        /* a start in the middle needs the decoder state of that place */
        if (data.sampleFormat == SAMPLE_FORMAT_DSP_ADPCM) {
            param = data.channelParam[i].adpcmInfo.param;
            AxVoice::CalcOffsetAdpcmParam(&param.pred_scale, &param.yn1, &param.yn2, offset, dataAddr, param);
        }

        for (int j = 0; j < self->mVoiceOutCount; j++) {
            AxVoice* axVoice = self->mAxVoice[i][j];
            if (axVoice == NULL) {
                continue;
            }

            axVoice->Setup(data.channelParam[i].dataAddr, (AxVoice::Format)data.sampleFormat, sampleRate);
            /* start, loop and end */
            axVoice->SetAddr(data.loopFlag, dataAddr, offset, data.loopStart, data.loopEnd);

            if (data.sampleFormat == SAMPLE_FORMAT_DSP_ADPCM) {
                axVoice->SetAdpcm(&param);
                axVoice->SetAdpcmLoop(&loopParam);
            }

            axVoice->SetSrcType(AxVoice::SRC_4TAP_AUTO, self->mPitch);
            axVoice->SetVoiceType(AxVoice::VOICE_TYPE_NORMAL);
        }
    }

    for (int i = 0; i < self->mVoiceOutCount; i++) {
        /* neutral values for each output voice */
        self->mVoiceOutParam[i].volume = 1.0f;
        self->mVoiceOutParam[i].pitch = 1.0f;
        self->mVoiceOutParam[i].pan = 0.0f;
        self->mVoiceOutParam[i].surroundPan = 0.0f;
        self->mVoiceOutParam[i].fxSend = 0.0f;
        self->mVoiceOutParam[i].lpf = 0.0f;
    }

    self->mIsPause = false;
    self->mIsPausing = false;
    self->mIsStarting = false;
    self->mIsStarted = false;
    /* these values must be sent to the DSP */
    self->mSyncFlag |= Voice::SYNC_AX_LPF | Voice::SYNC_AX_MIX | Voice::SYNC_AX_VE;
}
