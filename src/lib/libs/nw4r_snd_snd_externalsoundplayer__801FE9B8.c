/* lib/libs/nw4r_snd_snd_externalsoundplayer__801FE9B8.c: nw4r_snd_ExternalSoundPlayer_dtor. Belongs to lib/libs/nw4r_snd_snd_externalsoundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 801FE9B8 size 0x9C likely: object order, list of BasicSound */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Destructor. All sounds of this player lose their link to it. */
extern "C" ExternalSoundPlayer* nw4r_snd_ExternalSoundPlayer_dtor(ExternalSoundPlayer* self, int inCharge) {
    if (self != NULL) {
        BasicSoundExtPlayList::Iterator it = self->mSoundList.GetBeginIter();
        while (it != self->mSoundList.GetEndIter()) {
            BasicSoundExtPlayList::Iterator current = it++;
            current->DetachExternalSoundPlayer(self);
        }
        self->mSoundList.~BasicSoundExtPlayList();
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
