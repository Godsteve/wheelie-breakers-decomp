/* lib/libs/nw4r_snd_snd_voice_2__8021204C.c: nw4r_snd_Voice_SetPanCurve. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021204C size 0x20 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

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
