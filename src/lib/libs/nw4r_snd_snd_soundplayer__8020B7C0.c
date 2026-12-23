/* lib/libs/nw4r_snd_snd_soundplayer__8020B7C0.c: nw4r_snd_SoundPlayer_PauseAllSound. Belongs to lib/libs/nw4r_snd_snd_soundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020B7C0 size 0x88 likely: object order, SoundThread mutex around BasicSound lists */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Pauses or continues all sounds of this player. frames is the length of the fade. */
extern "C" void nw4r_snd_SoundPlayer_PauseAllSound(SoundPlayer* self, bool flag, int frames) {
    SoundThreadLock lock;

    for (BasicSoundPlayerPlayList::Iterator it = self->mSoundList.GetBeginIter(); it != self->mSoundList.GetEndIter();) {
        BasicSoundPlayerPlayList::Iterator curr = it++;
        curr->Pause(flag, frames);
    }
    lock.Unlock();
}
