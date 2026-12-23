/* lib/libs/nw4r_snd_snd_axvoice_6__801F8E10.c: nw4r_snd_AxVoice_SetSrc. Belongs to lib/libs/nw4r_snd_snd_axvoice_6.c, kept apart because its declarations differ from its neighbours'. */
/* 801F8E10 size 0x1CC likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the speed at which the samples are read, and so the pitch. initial also clears the state of the rate
 * converter and is used when a voice starts. */
extern "C" void nw4r_snd_AxVoice_SetSrc(AxVoice* self, f32 ratio, bool initial) {
    ut::InterruptState lock = ut::LockInterrupts();

    if (!self->mVpb.IsAvailable()) {
        lock.Unlock();
        return;
    }

    if (initial) {
        ratio = ut::Clamp(self->GetDspRatio(ratio), 0.0f, 65535.0f);
        /* fixed-point number with 16 bits behind the point */
        u32 ratioBits = 65536 * ratio;

        AXPBSRC src;

        src.ratioHi = ratioBits >> 16 & 0xFFFF;
        src.ratioLo = ratioBits & 0xFFFF;

        src.currentAddressFrac = 0;

        /* no old samples to blend with */
        src.last_samples[0] = 0;
        src.last_samples[1] = 0;
        src.last_samples[2] = 0;
        src.last_samples[3] = 0;

        self->mVpb.SetVoiceSrc(src);
    } else {
        ratio = self->GetDspRatio(ratio);
        self->mVpb.SetVoiceSrcRatio(ratio);
    }
    lock.Unlock();
}
