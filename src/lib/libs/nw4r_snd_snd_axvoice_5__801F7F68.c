/* lib/libs/nw4r_snd_snd_axvoice_5__801F7F68.c: nw4r_snd_AxVoice_SetAddr. Belongs to lib/libs/nw4r_snd_snd_axvoice_5.c, kept apart because its declarations differ from its neighbours'. */
/* 801F7F68 size 0x3D4 likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets start, loop and end address of a voice. All values are counted in samples and converted to DSP addresses
 * here. */
extern "C" void nw4r_snd_AxVoice_SetAddr(AxVoice* self, bool loop, const void* wave, u32 offset, u32 loopStart, u32 loopEnd) {
    ut::InterruptState lock = ut::LockInterrupts();

    u32 startAddr;
    u32 endAddr;
    u32 loopAddr;
    const void* buffer;

    if (!self->mVpb.IsAvailable()) {
        lock.Unlock();
        return;
    }

    /* the start lies behind the end: play only the silent buffer instead */
    if (offset > loopEnd) {
        buffer = AxManager::GetInstance().GetZeroBufferAddress();
        loop = false;

        startAddr = AxVoice::GetDspAddressBySample(buffer, 0, self->mFormat);
        loopAddr = AxVoice::GetDspAddressBySample(buffer, 0, self->mFormat);
        endAddr = AxVoice::GetDspAddressBySample(buffer, 1, self->mFormat);
    } else {
        /* without a loop the voice continues in the silent buffer after its end */
        if (loop) {
            loopAddr = AxVoice::GetDspAddressBySample(wave, loopStart, self->mFormat);
        } else {
            buffer = AxManager::GetInstance().GetZeroBufferAddress();
            loopAddr = AxVoice::GetDspAddressBySample(buffer, 0, self->mFormat);
        }

        startAddr = AxVoice::GetDspAddressBySample(wave, offset, self->mFormat);
        endAddr = AxVoice::GetDspAddressBySample(wave, loopEnd - 1, self->mFormat);
    }

    /* the DSP wants every address in two 16-bit halves */
    AXPBADDR addr;

    addr.loopFlag = loop;
    addr.format = AxVoice::GetAxFormat(self->mFormat);

    addr.loopAddressHi = loopAddr >> 16 & 0xFFFF;
    addr.loopAddressLo = loopAddr & 0xFFFF;

    addr.endAddressHi = endAddr >> 16 & 0xFFFF;
    addr.endAddressLo = endAddr & 0xFFFF;

    addr.currentAddressHi = startAddr >> 16 & 0xFFFF;
    addr.currentAddressLo = startAddr & 0xFFFF;

    self->mVpb.SetVoiceAddr(addr);
    lock.Unlock();
}
