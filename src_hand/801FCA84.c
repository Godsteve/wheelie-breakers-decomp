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
