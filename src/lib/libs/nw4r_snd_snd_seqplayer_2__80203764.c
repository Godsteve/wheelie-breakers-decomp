/* lib/libs/nw4r_snd_snd_seqplayer_2__80203764.c: nw4r_snd_SeqPlayer_NoteOn. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80203764 size 0x28 likely: vtable 802A31B0, object order */
#include "wb/libs.h"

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
