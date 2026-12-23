/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Updates all sounds of this player and sorts them by priority again. */
extern "C" void nw4r_snd_SoundPlayer_Update(SoundPlayer* self) {
    SoundThreadLock lock;

    for (BasicSoundPlayerPlayList::Iterator it = self->mSoundList.GetBeginIter(); it != self->mSoundList.GetEndIter();) {
        BasicSoundPlayerPlayList::Iterator curr = it++;
        curr->Update();
    }

    self->detail_SortAllPriorityList();
    lock.Unlock();
}
