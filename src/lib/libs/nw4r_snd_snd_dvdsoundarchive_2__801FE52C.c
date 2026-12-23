/* lib/libs/nw4r_snd_snd_dvdsoundarchive_2__801FE52C.c: nw4r_snd_DvdSoundArchive_DvdFileStream_CanCancel. Belongs to lib/libs/nw4r_snd_snd_dvdsoundarchive_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FE52C size 0x8 likely: vtable 802A2E98 slot order (ut FileStream) */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

class DvdFileStream;
/* Tells that reading from this stream can be canceled. */
extern "C" bool nw4r_snd_DvdSoundArchive_DvdFileStream_CanCancel(const DvdFileStream* self) {
    return true;
}
