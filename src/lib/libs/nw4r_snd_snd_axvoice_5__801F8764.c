/* lib/libs/nw4r_snd_snd_axvoice_5__801F8764.c: nw4r_snd_AxVoice_SetMix. Belongs to lib/libs/nw4r_snd_snd_axvoice_5.c, kept apart because its declarations differ from its neighbours'. */
/* 801F8764 size 0x624 likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sends new volumes to the DSP. Every volume moves to its target in small steps during one audio frame, which
 * avoids clicks. Returns true when at least one volume had not reached its target. */
extern "C" bool nw4r_snd_AxVoice_SetMix(AxVoice* self, const AxVoice::MixParam& param) {
    ut::InterruptState lock = ut::LockInterrupts();

    if (!self->mVpb.IsAvailable()) {
        lock.Unlock();
        return false;
    }

    /* a voice that is not running yet can start directly at the target */
    if (self->mFirstMixUpdateFlag || !self->IsRun()) {
        self->mMixPrev = param;
        self->mFirstMixUpdateFlag = false;
    }

    bool needUpdate = self->IsNeedNextUpdate(param);

    AXPBMIX mix;

    /* start values: where the last frame ended */
    mix.vL = self->mMixPrev.vL;
    mix.vR = self->mMixPrev.vR;
    mix.vS = self->mMixPrev.vS;

    mix.vAuxAL = self->mMixPrev.vAuxAL;
    mix.vAuxAR = self->mMixPrev.vAuxAR;
    mix.vAuxAS = self->mMixPrev.vAuxAS;

    mix.vAuxBL = self->mMixPrev.vAuxBL;
    mix.vAuxBR = self->mMixPrev.vAuxBR;
    mix.vAuxBS = self->mMixPrev.vAuxBS;

    mix.vAuxCL = self->mMixPrev.vAuxCL;
    mix.vAuxCR = self->mMixPrev.vAuxCR;
    mix.vAuxCS = self->mMixPrev.vAuxCS;

    /* change per sample */
    int vDeltaL = CalcAxvpbDelta(self->mMixPrev.vL, param.vL);
    int vDeltaR = CalcAxvpbDelta(self->mMixPrev.vR, param.vR);
    int vDeltaS = CalcAxvpbDelta(self->mMixPrev.vS, param.vS);

    int vDeltaAuxAL = CalcAxvpbDelta(self->mMixPrev.vAuxAL, param.vAuxAL);
    int vDeltaAuxAR = CalcAxvpbDelta(self->mMixPrev.vAuxAR, param.vAuxAR);
    int vDeltaAuxAS = CalcAxvpbDelta(self->mMixPrev.vAuxAS, param.vAuxAS);

    int vDeltaAuxBL = CalcAxvpbDelta(self->mMixPrev.vAuxBL, param.vAuxBL);
    int vDeltaAuxBR = CalcAxvpbDelta(self->mMixPrev.vAuxBR, param.vAuxBR);
    int vDeltaAuxBS = CalcAxvpbDelta(self->mMixPrev.vAuxBS, param.vAuxBS);

    int vDeltaAuxCL = CalcAxvpbDelta(self->mMixPrev.vAuxCL, param.vAuxCL);
    int vDeltaAuxCR = CalcAxvpbDelta(self->mMixPrev.vAuxCR, param.vAuxCR);
    int vDeltaAuxCS = CalcAxvpbDelta(self->mMixPrev.vAuxCS, param.vAuxCS);

    mix.vDeltaL = vDeltaL;
    mix.vDeltaR = vDeltaR;
    mix.vDeltaS = vDeltaS;

    mix.vDeltaAuxAL = vDeltaAuxAL;
    mix.vDeltaAuxAR = vDeltaAuxAR;
    mix.vDeltaAuxAS = vDeltaAuxAS;

    mix.vDeltaAuxBL = vDeltaAuxBL;
    mix.vDeltaAuxBR = vDeltaAuxBR;
    mix.vDeltaAuxBS = vDeltaAuxBS;

    mix.vDeltaAuxCL = vDeltaAuxCL;
    mix.vDeltaAuxCR = vDeltaAuxCR;
    mix.vDeltaAuxCS = vDeltaAuxCS;

    /* start values and steps go to the DSP together */
    self->mVpb.SetVoiceMix(mix, false);

    /* calculate where each volume ends after this frame; it is the next start value */
    if (param.vL == 0 || vDeltaL == 0) {
        self->mMixPrev.vL = param.vL;
    } else {
        self->mMixPrev.vL += vDeltaL * AX_SAMPLES_PER_FRAME;
    }

    if (param.vR == 0 || vDeltaR == 0) {
        self->mMixPrev.vR = param.vR;
    } else {
        self->mMixPrev.vR += vDeltaR * AX_SAMPLES_PER_FRAME;
    }

    if (param.vS == 0 || vDeltaS == 0) {
        self->mMixPrev.vS = param.vS;
    } else {
        self->mMixPrev.vS += vDeltaS * AX_SAMPLES_PER_FRAME;
    }

    /* the same for effect bus A */
    if (param.vAuxAL == 0 || vDeltaAuxAL == 0) {
        self->mMixPrev.vAuxAL = param.vAuxAL;
    } else {
        self->mMixPrev.vAuxAL += vDeltaAuxAL * AX_SAMPLES_PER_FRAME;
    }

    if (param.vAuxAR == 0 || vDeltaAuxAR == 0) {
        self->mMixPrev.vAuxAR = param.vAuxAR;
    } else {
        self->mMixPrev.vAuxAR += vDeltaAuxAR * AX_SAMPLES_PER_FRAME;
    }

    if (param.vAuxAS == 0 || vDeltaAuxAS == 0) {
        self->mMixPrev.vAuxAS = param.vAuxAS;
    } else {
        self->mMixPrev.vAuxAS += vDeltaAuxAS * AX_SAMPLES_PER_FRAME;
    }

    /* effect bus B */
    if (param.vAuxBL == 0 || vDeltaAuxBL == 0) {
        self->mMixPrev.vAuxBL = param.vAuxBL;
    } else {
        self->mMixPrev.vAuxBL += vDeltaAuxBL * AX_SAMPLES_PER_FRAME;
    }

    if (param.vAuxBR == 0 || vDeltaAuxBR == 0) {
        self->mMixPrev.vAuxBR = param.vAuxBR;
    } else {
        self->mMixPrev.vAuxBR += vDeltaAuxBR * AX_SAMPLES_PER_FRAME;
    }

    if (param.vAuxBS == 0 || vDeltaAuxBS == 0) {
        self->mMixPrev.vAuxBS = param.vAuxBS;
    } else {
        self->mMixPrev.vAuxBS += vDeltaAuxBS * AX_SAMPLES_PER_FRAME;
    }

    /* effect bus C */
    if (param.vAuxCL == 0 || vDeltaAuxCL == 0) {
        self->mMixPrev.vAuxCL = param.vAuxCL;
    } else {
        self->mMixPrev.vAuxCL += vDeltaAuxCL * AX_SAMPLES_PER_FRAME;
    }

    if (param.vAuxCR == 0 || vDeltaAuxCR == 0) {
        self->mMixPrev.vAuxCR = param.vAuxCR;
    } else {
        self->mMixPrev.vAuxCR += vDeltaAuxCR * AX_SAMPLES_PER_FRAME;
    }

    if (param.vAuxCS == 0 || vDeltaAuxCS == 0) {
        self->mMixPrev.vAuxCS = param.vAuxCS;
    } else {
        self->mMixPrev.vAuxCS += vDeltaAuxCS * AX_SAMPLES_PER_FRAME;
    }

    lock.Unlock();
    return needUpdate;
}
