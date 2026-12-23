/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Marks values of all active voices as changed. syncFlag tells which ones, for example the mix after a change
 * of the output mode. */
extern "C" void nw4r_snd_VoiceManager_UpdateAllVoicesSync(VoiceManager* self, u32 syncFlag) {
    ut::InterruptLock lock;

    for (VoiceList::Iterator it = self->mPrioVoiceList.GetBeginIter(); it != self->mPrioVoiceList.GetEndIter();) {
        VoiceList::Iterator cur = it++;
        if (cur->mIsActive) {
            cur->mSyncFlag |= syncFlag;
        }
    }
    lock.Unlock();
}
