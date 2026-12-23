/* lib/libs/nw4r_snd_snd_axvoice__801F767C.c: nw4r_snd_AxVoice_SetLoopEnd. Belongs to lib/libs/nw4r_snd_snd_axvoice.c, kept apart because its declarations differ from its neighbours'. */
/* 801F767C size 0x12C likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the end of the loop, or of the sound. samples is a count, so the last sample played is samples - 1. */
extern "C" void nw4r_snd_AxVoice_SetLoopEnd(AxVoice* self, const void* base, u32 samples) {
    ut::InterruptState lock = ut::LockInterrupts();

    if (!self->mVpb.IsAvailable()) {
        lock.Unlock();
        return;
    }

    u32 addr = AxVoice::GetDspAddressBySample(base, samples - 1, self->mFormat);
    self->mVpb.SetVoiceEndAddr(addr);
    lock.Unlock();
}
