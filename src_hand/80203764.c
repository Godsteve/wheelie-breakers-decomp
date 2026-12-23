/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Starts a note of the given bank through the callback that was set for this sequence. */
extern "C" Channel* nw4r_snd_SeqPlayer_NoteOn(SeqPlayer* self, int bankNo, const NoteOnInfo& info) {
    return self->mParserParam.callback->NoteOn(self, bankNo, info);
}
