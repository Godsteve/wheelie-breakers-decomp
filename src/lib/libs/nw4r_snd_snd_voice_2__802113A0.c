/* lib/libs/nw4r_snd_snd_voice_2__802113A0.c: nw4r_snd_Voice_Calc. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802113A0 size 0x218 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Calculates the DSP values that have changed: pitch, volume, mix, low-pass filter and remote filter. Bits in
 * mSyncFlag tell which of them need it. */
extern "C" void nw4r_snd_Voice_Calc(Voice* self) {
    if (!self->mIsStarting) {
        return;
    }

    if (self->mSyncFlag & Voice::SYNC_AX_SRC) {
        self->CalcAxSrc(false);
        self->mSyncFlag &= ~Voice::SYNC_AX_SRC;
    }

    if (self->mSyncFlag & Voice::SYNC_AX_VE) {
        self->CalcAxVe();
        self->mSyncFlag &= ~Voice::SYNC_AX_VE;
    }

    if (self->mSyncFlag & Voice::SYNC_AX_MIX) {
        /* true means that a volume is still moving, so the bit stays set */
        if (!self->CalcAxMix()) {
            self->mSyncFlag &= ~Voice::SYNC_AX_MIX;
        }
    }

    if (self->mSyncFlag & Voice::SYNC_AX_LPF) {
        self->CalcAxLpf();
        self->mSyncFlag &= ~Voice::SYNC_AX_LPF;
    }

    if (self->mSyncFlag & Voice::SYNC_AX_REMOTE) {
        self->CalcAxRemoteFilter();
        self->mSyncFlag &= ~Voice::SYNC_AX_REMOTE;
    }
}
