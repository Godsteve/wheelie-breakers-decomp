/* lib/libs/nw4r_snd_snd_soundarchiveplayer__80208CBC.c: nw4r_snd_SoundArchivePlayer_dtor. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80208CBC size 0xB8 likely: vtable 802A3340, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" const void* const nw4r_snd_SoundArchivePlayer_vtable[];
/* Destructor. Destroys the three sound managers. */
extern "C" SoundArchivePlayer* nw4r_snd_SoundArchivePlayer_dtor(SoundArchivePlayer* self, int inCharge) {
    if (self != NULL) {
        *reinterpret_cast<const void**>(reinterpret_cast<u8*>(self) + 8) = nw4r_snd_SoundArchivePlayer_vtable;
        *reinterpret_cast<const void**>(reinterpret_cast<u8*>(self) + 0xC) = nw4r_snd_SoundArchivePlayer_vtable + 5;
        DisposeCallbackManager::GetInstance().UnregisterDisposeCallback(self);
        self->mWaveSoundManager.~SoundInstanceManager<WaveSound>();
        self->mStrmSoundManager.~SoundInstanceManager<StrmSound>();
        self->mSeqSoundManager.~SoundInstanceManager<SeqSound>();
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
