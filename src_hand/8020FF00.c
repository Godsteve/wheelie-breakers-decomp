/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" const void* const nw4r_snd_StrmSound_vtable[];
inline void InitTrackVolume(StrmSound* self) {
    MoveValue<f32, int>* volume = self->trackLoudness_;
    do {
        volume->InitValue(0.0f);
        volume++;
    } while (volume < &self->trackLoudness_[8]);
}
/* Constructor of a stream sound. Contains the stream player and a volume for each of its eight tracks. */
extern "C" StrmSound* nw4r_snd_StrmSound_ctor(StrmSound* self, SoundInstanceManager<StrmSound>* manager, int priority, int ambientPriority) {
    nw4r_snd_BasicSound_ctor(self, priority, ambientPriority);
    SetVtable(self, nw4r_snd_StrmSound_vtable);
    nw4r_snd_StrmPlayer_ctor(&self->mStrmPlayer);
    self->mTempSpecialHandle = NULL;
    self->mManager = manager;
    InitTrackVolume(self);
    return self;
}
