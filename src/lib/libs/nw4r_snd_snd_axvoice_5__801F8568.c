/* lib/libs/nw4r_snd_snd_axvoice_5__801F8568.c: IsNeedNextUpdate__Q44nw4r3snd6detail7AxVoiceCFRCQ54nw4r3snd6detail7AxVoice8MixParam. Belongs to lib/libs/nw4r_snd_snd_axvoice_5.c, kept apart because its declarations differ from its neighbours'. */
/* 801F8568 size 0x124 guess: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Tells whether any of the twelve volumes (main, aux A, B and C, each left, right and surround) differs from
 * the values of the last update. */
bool AxVoice::IsNeedNextUpdate(const MixParam& param) const {
    /* main output */
    if (mMixPrev.vL != param.vL) {
        return true;
    }
    if (mMixPrev.vR != param.vR) {
        return true;
    }
    if (mMixPrev.vS != param.vS) {
        return true;
    }
    /* effect bus A */
    if (mMixPrev.vAuxAL != param.vAuxAL) {
        return true;
    }
    if (mMixPrev.vAuxAR != param.vAuxAR) {
        return true;
    }
    if (mMixPrev.vAuxAS != param.vAuxAS) {
        return true;
    }
    /* effect bus B */
    if (mMixPrev.vAuxBL != param.vAuxBL) {
        return true;
    }
    if (mMixPrev.vAuxBR != param.vAuxBR) {
        return true;
    }
    if (mMixPrev.vAuxBS != param.vAuxBS) {
        return true;
    }
    /* effect bus C */
    if (mMixPrev.vAuxCL != param.vAuxCL) {
        return true;
    }
    if (mMixPrev.vAuxCR != param.vAuxCR) {
        return true;
    }
    if (mMixPrev.vAuxCS != param.vAuxCS) {
        return true;
    }

    return false;
}
