/* lib/libs/nw4r_snd_snd_basicsound_2__801FC9B8.c: nw4r_snd_BasicSound_SetAmbientInfo. Belongs to lib/libs/nw4r_snd_snd_basicsound_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC9B8 size 0xCC likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Gives the sound its 3D data and the callbacks that use it. The data is copied into memory from the allocator
 * callback; without free memory nothing changes. */
extern "C" void nw4r_snd_BasicSound_SetAmbientInfo(BasicSound* self, const BasicSound::AmbientInfo& info) {
    void* arg = info.argAllocaterCallback->detail_AllocAmbientArg(info.argSize);
    if (arg == NULL) {
        return;
    }
    memcpy(arg, info.arg, info.argSize);

    /* keep the callbacks, but point to the own copy of the data */
    self->ambient_ = info;
    self->ambient_.arg = arg;

    if (info.paramUpdateCallback != NULL) {
        /* a surround sound may need several voices for each channel */
        int voiceOutCount = self->ambient_.paramUpdateCallback->GetRequiredVoiceOutCount(arg, self->mId);
        if (voiceOutCount > BasicSound::VOICE_OUT_COUNT_MAX) {
            voiceOutCount = BasicSound::VOICE_OUT_COUNT_MAX;
        }
        self->mVoiceOutCount = voiceOutCount;
    }
}
