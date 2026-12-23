/* lib/libs/nw4r_snd_snd_dvdsoundarchive_3__801FE554.c: nw4r_snd_DvdSoundArchive_DvdFileStream_CanAsync. Belongs to lib/libs/nw4r_snd_snd_dvdsoundarchive_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801FE554 size 0x8 likely: vtable 802A2E98 slot order (ut FileStream) */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

class DvdFileStream;
/* Tells that this stream does not support reading in the background. */
extern "C" bool nw4r_snd_DvdSoundArchive_DvdFileStream_CanAsync(const DvdFileStream* self) {
    return false;
}
