/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Removes the link to a sound actor from every sound of this player. */
extern "C" void nw4r_snd_ExternalSoundPlayer_detachSoundActorAll(ExternalSoundPlayer* self, SoundActor* actor) {
    for (BasicSoundExtPlayList::Iterator it = self->mSoundList.GetBeginIter(); it != self->mSoundList.GetEndIter();) {
        BasicSoundExtPlayList::Iterator curr = it++;
        curr->DetachSoundActor(actor);
    }
}
