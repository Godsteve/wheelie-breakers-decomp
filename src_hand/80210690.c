/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Removes the link between the handle and its stream. The stream goes on playing. */
extern "C" void nw4r_snd_StrmSoundHandle_DetachSound(StrmSoundHandle* self) {
    if (self->IsAttachedSound()) {
        if (self->mSound->mTempSpecialHandle == self) {
            self->mSound->mTempSpecialHandle = NULL;
        }
    }
    if (self->mSound != NULL) {
        self->mSound = NULL;
    }
}
