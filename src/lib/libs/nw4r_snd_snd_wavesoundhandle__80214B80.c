/* lib/libs/nw4r_snd_snd_wavesoundhandle__80214B80.c: nw4r_snd_WaveSoundHandle_DetachSound. Belongs to lib/libs/nw4r_snd_snd_wavesoundhandle.c, kept apart because its declarations differ from its neighbours'. */
/* 80214B80 size 0x38 likely: object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Removes the link between the handle and its wave sound. The sound goes on playing. */
extern "C" void nw4r_snd_WaveSoundHandle_DetachSound(WaveSoundHandle* self) {
    if (self->IsAttachedSound()) {
        if (self->mSound->mTempSpecialHandle == self) {
            self->mSound->mTempSpecialHandle = NULL;
        }
    }
    if (self->mSound != NULL) {
        self->mSound = NULL;
    }
}
