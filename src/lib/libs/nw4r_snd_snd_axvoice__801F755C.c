/* lib/libs/nw4r_snd_snd_axvoice__801F755C.c: nw4r_snd_AxVoice_SetLoopStart. Belongs to lib/libs/nw4r_snd_snd_axvoice.c, kept apart because its declarations differ from its neighbours'. */
/* 801F755C size 0x120 likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the sample at which a loop starts. base is the start of the sound data. */
extern "C" void nw4r_snd_AxVoice_SetLoopStart(AxVoice* self, const void* base, u32 samples) {
    ut::InterruptState lock = ut::LockInterrupts();

    if (!self->mVpb.IsAvailable()) {
        lock.Unlock();
        return;
    }

    u32 addr = AxVoice::GetDspAddressBySample(base, samples, self->mFormat);
    self->mVpb.SetVoiceLoopAddr(addr);
    lock.Unlock();
}
