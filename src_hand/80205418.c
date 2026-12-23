/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" const void* const nw4r_snd_Sound3DActor_vtable[];
extern "C" void __dt__Q34nw4r3snd10SoundActorFv(SoundActor* self, int inCharge);
/* takes every sound of the actor away from its callback */
inline void DetachSounds(Sound3DActor* self) {
    for (int i = 0; i < 4; i++) {
        BasicSoundExtPlayList::Iterator it = self->mActorPlayers[i].mSoundList.GetBeginIter();
        while (it != self->mActorPlayers[i].mSoundList.GetEndIter()) {
            BasicSoundExtPlayList::Iterator current = it++;
            SoundHandle handle;
            handle.detail_AttachSoundAsTempHandle(&*current);
            if (handle.mSound != NULL) {
                handle.mSound->ambient_.argUpdateCallback = NULL;
            }
            handle.DetachSound();
        }
    }
}
/* Destructor. The sounds of the actor lose their link to its position and play on where they were. */
extern "C" Sound3DActor* nw4r_snd_Sound3DActor_dtor(Sound3DActor* self, int inCharge) {
    if (self != NULL) {
        /* this class has two function tables */
        SetVtable(self, nw4r_snd_Sound3DActor_vtable);
        self->vtable2 = (void*)(nw4r_snd_Sound3DActor_vtable + 7);
        DetachSounds(self);
        __dt__Q34nw4r3snd10SoundActorFv(self, 0);
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
