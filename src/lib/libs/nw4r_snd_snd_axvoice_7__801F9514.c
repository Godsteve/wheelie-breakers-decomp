/* lib/libs/nw4r_snd_snd_axvoice_7__801F9514.c: nw4r_snd_AxVoiceParamBlock_UpdateDelta. Belongs to lib/libs/nw4r_snd_snd_axvoice_7.c, kept apart because its declarations differ from its neighbours'. */
/* 801F9514 size 0x1A4 likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* the negation is unsigned: with -x the compiler makes the version without a branch */
inline int AbsVolume(int x) { return x < 0 ? static_cast<int>(-static_cast<u32>(x)) : x; }
/* Calculates how much the volume of a voice changes per sample in the next audio frame, so that it reaches the
 * wanted volume without clicks. */
extern "C" void nw4r_snd_AxVoiceParamBlock_UpdateDelta(AxVoiceParamBlock* self) {
    ut::InterruptLock lock;

    if (!self->IsAvailable()) {
        lock.Unlock();
        return;
    }

    self->mVpb->pb.ve.currentVolume = self->mPrevVeSetting.currentVolume;

    /* exact step, rounded towards zero */
    s16 deltaIn =
        (self->mVolume - self->mPrevVeSetting.currentVolume) / AX_SAMPLES_PER_FRAME;
    /* second candidate: a step of 1 up or down */
    s16 deltaOut = (deltaIn + (deltaIn > 0 ? 1 : 0) != 0) ? 1 : -1;

    int predIn =
        self->mPrevVeSetting.currentVolume + (deltaIn * AX_SAMPLES_PER_FRAME);
    int predOut =
        self->mPrevVeSetting.currentVolume + (deltaOut * AX_SAMPLES_PER_FRAME);

    /* use the step that ends nearer to the target */
    if (AbsVolume(self->mVolume - predIn) < AbsVolume(self->mVolume - predOut)) {
        self->mVpb->pb.ve.currentDelta = deltaIn;
    } else {
        self->mVpb->pb.ve.currentDelta = deltaOut;
    }

    int nextVolume = self->mPrevVeSetting.currentVolume +
                     (self->mVpb->pb.ve.currentDelta * AX_SAMPLES_PER_FRAME);

    /* keep the volume between 0 and 32767 */
    if (nextVolume < 0) {
        self->mVpb->pb.ve.currentDelta =
            -self->mPrevVeSetting.currentVolume / AX_SAMPLES_PER_FRAME;
    } else if (nextVolume > 32767) {
        self->mVpb->pb.ve.currentDelta =
            (32767 - self->mPrevVeSetting.currentVolume) / AX_SAMPLES_PER_FRAME;
    }

    /* the volume stands still, so the last small error can be removed */
    if (self->mVpb->pb.ve.currentDelta == 0 && self->mPrevVeSetting.currentDelta == 0) {
        self->mVpb->pb.ve.currentVolume = self->mVolume;
    }

    /* tell the DSP library which values are new */
    self->mSync &= ~AX_PBSYNC_VE_DELTA;
    self->mSync |= AX_PBSYNC_VE;

    self->mPrevVeSetting.currentVolume = self->mVpb->pb.ve.currentVolume;
    self->mPrevVeSetting.currentDelta = self->mVpb->pb.ve.currentDelta;

    self->mVpb->sync |= self->mSync;
    self->mSync = 0;
    lock.Unlock();
}
