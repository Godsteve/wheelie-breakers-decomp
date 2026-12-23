/* lib/libs/nw4r_snd_snd_voice_2__80212870.c: nw4r_snd_Voice_CalcMix. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80212870 size 0xEC likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Calculates the mix of every DSP voice for the TV and the Wii Remote speakers. Returns true when a volume is
 * still moving and the function must run again. */
extern "C" bool nw4r_snd_Voice_CalcMix(Voice* self) {
    AxVoice::MixParam param;
    AxVoice::RemoteMixParam rmtParam;
    bool nextUpdate = false;

    for (int i = 0; i < self->mChannelCount; i++) {
        for (int j = 0; j < self->mVoiceOutCount; j++) {
            AxVoice* axVoice = self->mAxVoice[i][j];
            if (axVoice == NULL) {
                continue;
            }

            self->CalcMixParam(i, j, &param, &rmtParam);
            nextUpdate |= axVoice->SetMix(param);

            /* no remote is used */
            if (self->mOutputLineFlag == 0 || self->mOutputLineFlag == OUTPUT_LINE_MAIN) {
                axVoice->EnableRemote(false);
            } else {
                axVoice->EnableRemote(true);
                axVoice->SetRmtMix(rmtParam);
            }
        }
    }

    return nextUpdate;
}
