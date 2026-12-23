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
