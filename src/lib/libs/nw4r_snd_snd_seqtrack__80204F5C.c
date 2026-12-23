/* lib/libs/nw4r_snd_snd_seqtrack__80204F5C.c: nw4r_snd_SeqTrack_GetVariablePtr. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 80204F5C size 0x20 likely: vtable 802A3268, object order */
#include "wb/libs.h"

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
