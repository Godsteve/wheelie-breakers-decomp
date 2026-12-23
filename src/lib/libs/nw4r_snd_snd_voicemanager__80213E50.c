/* lib/libs/nw4r_snd_snd_voicemanager__80213E50.c: NotifyVoiceUpdate__Q44nw4r3snd6detail12VoiceManagerFv. Belongs to lib/libs/nw4r_snd_snd_voicemanager.c, kept apart because its declarations differ from its neighbours'. */
/* 80213E50 size 0x68 likely: guarded static 803936AC, Voice size 0x11C */
#include "wb/libs.h"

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
