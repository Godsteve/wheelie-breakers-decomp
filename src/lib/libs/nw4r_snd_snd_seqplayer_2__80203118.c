/* lib/libs/nw4r_snd_snd_seqplayer_2__80203118.c: nw4r_snd_SeqPlayer_GetVariablePtr. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80203118 size 0x3C likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the address of a sequence variable. The first group belongs to this sequence, the next one is shared
 * by all sequences. NULL for a wrong number. */
extern "C" volatile s16* nw4r_snd_SeqPlayer_GetVariablePtr(SeqPlayer* self, int idx) {
    if (idx < SeqPlayer::LOCAL_VARIABLE_NUM) {
        return &self->mLocalVariable[idx];
    }
    if (idx < SeqPlayer::VARIABLE_NUM) {
        return &nw4r_snd_SeqPlayer_mGlobalVariable[idx - SeqPlayer::LOCAL_VARIABLE_NUM];
    }
    return NULL;
}
