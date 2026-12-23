/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the address of a variable of this track, or NULL for a wrong number. */
extern "C" volatile s16* nw4r_snd_SeqTrack_GetVariablePtr(SeqTrack* self, int idx) {
    if (idx < SeqTrack::VARIABLE_NUM) {
        return &self->mTrackVariable[idx];
    }
    return NULL;
}
