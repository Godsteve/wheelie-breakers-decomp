/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Updates all voices in three rounds: find finished ones, calculate new values, send them to the DSP. */
extern "C" void nw4r_snd_VoiceManager_UpdateAllVoices(VoiceManager* self) {
    for (VoiceList::Iterator it = self->mPrioVoiceList.GetBeginIter(); it != self->mPrioVoiceList.GetEndIter();) {
        VoiceList::Iterator cur = it++;
        /* a voice can leave the list here, so the next one is read first */
        cur->StopFinished();
    }

    for (VoiceList::Iterator it = self->mPrioVoiceList.GetBeginIter(); it != self->mPrioVoiceList.GetEndIter();) {
        VoiceList::Iterator cur = it++;
        cur->Calc();
    }

    /* no interrupt, so that all voices change in the same audio frame */
    ut::InterruptState lock = ut::LockInterrupts();

    for (VoiceList::Iterator it = self->mPrioVoiceList.GetBeginIter(); it != self->mPrioVoiceList.GetEndIter();) {
        VoiceList::Iterator cur = it++;
        cur->Update();
    }
    lock.Unlock();
}
