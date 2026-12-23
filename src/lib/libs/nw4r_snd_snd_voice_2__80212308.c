/* lib/libs/nw4r_snd_snd_voice_2__80212308.c: nw4r_snd_Voice_SetVoiceOutParam. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80212308 size 0x48 guess: copies per-channel block of 0x18 bytes */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets volume, pitch and position of one output voice. A sound can have several output voices with different
 * values. */
extern "C" void nw4r_snd_Voice_SetVoiceOutParam(Voice* self, int voice, const VoiceOutParam& param) {
    VoiceOutParam& out = self->mVoiceOutParam[voice];
    /* read first and written afterwards */
    f32 pitch, volume, pan;

    volume = param.volume;
    pitch = param.pitch;
    pan = param.pan;
    out.volume = volume;
    out.pitch = pitch;
    out.pan = pan;
    out.surroundPan = param.surroundPan;
    out.fxSend = param.fxSend;
    out.lpf = param.lpf;

    /* everything must be calculated again */
    self->mSyncFlag |= Voice::SYNC_AX_SRC | Voice::SYNC_AX_VE | Voice::SYNC_AX_MIX | Voice::SYNC_AX_LPF;
}
