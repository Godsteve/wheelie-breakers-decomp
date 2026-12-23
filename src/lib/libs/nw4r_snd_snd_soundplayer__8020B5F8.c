/* lib/libs/nw4r_snd_snd_soundplayer__8020B5F8.c: nw4r_snd_SoundPlayer_dtor. Belongs to lib/libs/nw4r_snd_snd_soundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020B5F8 size 0xD4 likely: object order, SoundThread mutex around BasicSound lists */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Destructor. Stops all sounds of the player at once. */
extern "C" SoundPlayer* nw4r_snd_SoundPlayer_dtor(SoundPlayer* self, int inCharge) {
    if (self != NULL) {
        SoundThreadLock lock;
        BasicSoundPlayerPlayList::Iterator it = self->mSoundList.GetBeginIter();
        while (it != self->mSoundList.GetEndIter()) {
            BasicSoundPlayerPlayList::Iterator current = it++;
            current->Stop(0);
        }
        lock.Unlock();

        self->mHeapList.~PlayerHeapList();
        self->mPriorityList.~BasicSoundPlayerPrioList();
        self->mSoundList.~BasicSoundPlayerPlayList();
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
