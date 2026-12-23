/* lib/libs/nw4r_snd_snd_axvoice_2__801F7840.c: nw4r_snd_AxVoice_StopAtPoint. Belongs to lib/libs/nw4r_snd_snd_axvoice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801F7840 size 0x1FC likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Lets the voice play up to the given sample and then stop. The loop is switched off and the jump address
 * points to the silent buffer. */
extern "C" void nw4r_snd_AxVoice_StopAtPoint(AxVoice* self, const void* base, u32 samples) {
    ut::InterruptState lock = ut::LockInterrupts();

    if (!self->mVpb.IsAvailable()) {
        lock.Unlock();
        return;
    }

    const void* buffer = AxManager::GetInstance().GetZeroBufferAddress();
    u32 begin = AxVoice::GetDspAddressBySample(buffer, 0, self->mFormat);
    u32 end = AxVoice::GetDspAddressBySample(base, samples - 1, self->mFormat);

    /* after the end the DSP continues with silence */
    self->mVpb.SetVoiceLoopAddr(begin);
    self->mVpb.SetVoiceEndAddr(end);
    self->mVpb.SetVoiceLoop(false);
    lock.Unlock();
}
