/* lib/libs/nw4r_snd_snd_seqplayer_2__80202D5C.c: nw4r_snd_SeqPlayer_CallSeqUserprocCallback. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80202D5C size 0x98 likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Runs the function of the game that a "user procedure" command in a sequence asks for.
 * The game may read and change the variables of the sequence and the result of its last comparison. */
extern "C" void nw4r_snd_SeqPlayer_CallSeqUserprocCallback(SeqPlayer* self, u16 procId, SeqTrack* track) {
    if (self->userCommandCallback_ == NULL) {
        return;
    }
    SeqTrack::ParserTrackParam& trackParam = track->GetParserTrackParam();
    UserCommandValues values;
    values.songValues = self->mLocalVariable;
    values.globalVariable = nw4r_snd_SeqPlayer_mGlobalVariable;
    values.trackValues = track->GetVariablePtr(0);
    values.cmpFlag = trackParam.cmpFlag;
    self->userCommandCallback_(procId, &values, self->userCommandArg_);
    trackParam.cmpFlag = values.cmpFlag; /* the following conditional commands use the new result */
}
