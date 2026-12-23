/* lib/libs/nw4r_snd_snd_axvoice_2__801F7AD4.c: nw4r_snd_AxVoice_GetCurrentPlayingSample. Belongs to lib/libs/nw4r_snd_snd_axvoice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801F7AD4 size 0x1AC likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the number of the sample that is played now, or the total number of samples when the voice has
 * finished. */
extern "C" u32 nw4r_snd_AxVoice_GetCurrentPlayingSample(const AxVoice* self) {
    ut::InterruptLock lock;

    if (!self->mVpb.IsAvailable()) {
        lock.Unlock();
        return 0;
    }

    /* nothing is loaded */
    if (self->mWaveData == NULL) {
        lock.Unlock();
        return 0;
    }

    /* the current address lies in the silent buffer, so count from the end address */
    if (self->IsPlayFinished()) {
        u32 end = self->mVpb.GetEndAddress();
        const void* base = self->mWaveData;
        u32 samples = AxVoice::GetSampleByDspAddress(base, end, self->mFormat);
        lock.Unlock();
        return samples + 1;
    }

    /* still playing: convert the DSP address to a sample number */
    u32 now = self->mVpb.GetCurrentAddress();
    const void* base = self->mWaveData;
    u32 samples = AxVoice::GetSampleByDspAddress(base, now, self->mFormat);
    lock.Unlock();
    return samples;
}
