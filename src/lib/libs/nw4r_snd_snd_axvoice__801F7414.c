/* lib/libs/nw4r_snd_snd_axvoice__801F7414.c: nw4r_snd_AxVoice_IsPlayFinished. Belongs to lib/libs/nw4r_snd_snd_axvoice.c, kept apart because its declarations differ from its neighbours'. */
/* 801F7414 size 0x148 likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Tells whether the voice has played its data to the end. A finished voice runs in the silent buffer, so the
 * function checks whether the current DSP address lies there. */
extern "C" bool nw4r_snd_AxVoice_IsPlayFinished(const AxVoice* self) {
    ut::InterruptLock lock;

    /* no sound data, so nothing was played */
    if (self->mWaveData == NULL) {
        lock.Unlock();
        return false;
    }

    u32 dspAddr = self->mVpb.GetCurrentAddress();
    const void* buffer = AxManager::GetInstance().GetZeroBufferAddress();
    u32 begin = AxVoice::GetDspAddressBySample(buffer, 0, self->mFormat);
    u32 end;

    /* the length of the silent buffer depends on the size of a sample */
    switch (self->mFormat) {
    case AxVoice::FORMAT_ADPCM:
        end = begin + 0x200;
        break;
    case AxVoice::FORMAT_PCM8:
        end = begin + 0x100;
        break;
    case AxVoice::FORMAT_PCM16:
        end = begin + 0x80;
        break;
    default:
        lock.Unlock();
        return false;
    }

    /* inside the silent buffer: finished */
    if (begin <= dspAddr && dspAddr < end) {
        lock.Unlock();
        return true;
    }

    lock.Unlock();
    return false;
}
