/* lib/libs/nw4r_snd_snd_axvoice_5__801F841C.c: nw4r_snd_AxVoice_SetAdpcm. Belongs to lib/libs/nw4r_snd_snd_axvoice_5.c, kept apart because its declarations differ from its neighbours'. */
/* 801F841C size 0x14C likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Gives the voice its decoder values. ADPCM data brings its own values; the uncompressed formats need no
 * filter, only a fixed gain. */
extern "C" void nw4r_snd_AxVoice_SetAdpcm(AxVoice* self, const AdpcmParam* param) {
    ut::InterruptLock lock;
    AXPBADPCM adpcm;

    if (!self->mVpb.IsAvailable()) {
        lock.Unlock();
        return;
    }

    switch (self->mFormat) {
    case AxVoice::FORMAT_ADPCM: {
        memcpy(adpcm.a, param->coef, sizeof(adpcm.a));
        adpcm.gain = param->gain;
        adpcm.pred_scale = param->pred_scale;
        adpcm.yn1 = param->yn1;
        adpcm.yn2 = param->yn2;
        break;
    }

    case AxVoice::FORMAT_PCM16: {
        memset(adpcm.a, 0, sizeof(adpcm.a));
        /* gain of 1 for 16-bit samples */
        adpcm.gain = 0x800;
        adpcm.pred_scale = 0;
        adpcm.yn1 = 0;
        adpcm.yn2 = 0;
        break;
    }

    case AxVoice::FORMAT_PCM8: {
        memset(adpcm.a, 0, sizeof(adpcm.a));
        /* gain of 1 for 8-bit samples */
        adpcm.gain = 0x100;
        adpcm.pred_scale = 0;
        adpcm.yn1 = 0;
        adpcm.yn2 = 0;
        break;
    }
    }

    self->mVpb.SetVoiceAdpcm(adpcm);
    lock.Unlock();
}
