/* lib/libs/nw4r_snd_snd_soundplayer__8020B6CC.c: nw4r_snd_SoundPlayer_Update. Belongs to lib/libs/nw4r_snd_snd_soundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020B6CC size 0x7C likely: object order, SoundThread mutex around BasicSound lists */
#include "wb/libs.h"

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
