/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Chooses the volume curve that is used when the sound moves between left and right. */
extern "C" void nw4r_snd_Voice_SetPanCurve(Voice* self, PanCurve curve) {
    if (curve == self->mPanCurve) {
        return;
    }

    self->mPanCurve = curve;
    self->mSyncFlag |= Voice::SYNC_AX_MIX;
}
