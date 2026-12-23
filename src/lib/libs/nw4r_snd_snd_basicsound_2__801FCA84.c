/* lib/libs/nw4r_snd_snd_basicsound_2__801FCA84.c: nw4r_snd_BasicSound_GetAmbientPriority. Belongs to lib/libs/nw4r_snd_snd_basicsound_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FCA84 size 0x38 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the priority change caused by the 3D position, or 0 for a sound without position. */
extern "C" int nw4r_snd_BasicSound_GetAmbientPriority(const BasicSound::AmbientInfo& info, u32 soundId) {
    if (info.paramUpdateCallback == NULL) {
        return 0;
    }
    return info.paramUpdateCallback->detail_GetAmbientPriority(info.arg, soundId);
}
