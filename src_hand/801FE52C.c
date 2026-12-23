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
