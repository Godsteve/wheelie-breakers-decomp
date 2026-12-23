/* lib/libs/nw4r_snd_snd_soundplayer__8020B748.c: nw4r_snd_SoundPlayer_StopAllSound. Belongs to lib/libs/nw4r_snd_snd_soundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020B748 size 0x78 likely: object order, SoundThread mutex around BasicSound lists */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Stops all sounds of this player with a fade-out over the given number of frames. */
extern "C" void nw4r_snd_SoundPlayer_StopAllSound(SoundPlayer* self, int frames) {
    SoundThreadLock lock;

    for (BasicSoundPlayerPlayList::Iterator it = self->mSoundList.GetBeginIter(); it != self->mSoundList.GetEndIter();) {
        BasicSoundPlayerPlayList::Iterator curr = it++;
        curr->Stop(frames);
    }
    lock.Unlock();
}
