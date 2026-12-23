/* lib/libs/nw4r_snd_snd_fxreverbhi_2__801FFB98.c: UpdateBuffer__Q34nw4r3snd10FxReverbHiFiPPvUlQ34nw4r3snd12SampleFormatfQ34nw4r3snd10OutputMode. Belongs to lib/libs/nw4r_snd_snd_fxreverbhi_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FFB98 size 0x58 likely: vtable 802A2F20 slot order, AXFXReverbHi calls */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
#include "wb/lib_r4g.h"

using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" void AXFXReverbHiExpCallback(void* buffers[3], AXFX_REVERBHI_EXP* reverb);

/* Runs the reverb over one block of sound: left, right and surround. */
void FxReverbHi::UpdateBuffer(int channels, void** buffer, ulong size, SampleFormat format, f32 sampleRate, OutputMode mode) {
    void* buffers[3];

    if (!mActive) {
        return;
    }
    /* In Dolby Pro Logic II mode the channels mean something else. */
    if (mode == OUTPUT_MODE_DPL2) {
        return;
    }

    buffers[0] = buffer[0];
    buffers[1] = buffer[1];
    buffers[2] = buffer[2];
    AXFXReverbHiExpCallback(buffers, &mAxfxParam);
}
