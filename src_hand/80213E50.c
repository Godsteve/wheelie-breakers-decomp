/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Resets the volume steps of all voices, so that no volume goes on changing. */
void VoiceManager::NotifyVoiceUpdate() {
    ut::InterruptState lock = ut::LockInterrupts();

    for (VoiceList::Iterator it = mPrioVoiceList.GetBeginIter(); it != mPrioVoiceList.GetEndIter();) {
        VoiceList::Iterator cur = it++;
        cur->ResetDelta();
    }
    lock.Unlock();
}
