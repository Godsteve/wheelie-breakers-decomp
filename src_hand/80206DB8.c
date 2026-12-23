/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* the symbol names another function: this is detail_ReadSound3DParam */
extern "C" bool detail_ReadSound3DParam__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive12Sound3DParam(const SoundArchive* self, u32 id, SoundArchive::Sound3DParam* param) {
    return self->mFileReader->ReadSound3DParam(id, param);
}
