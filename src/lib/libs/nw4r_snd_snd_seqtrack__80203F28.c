/* lib/libs/nw4r_snd_snd_seqtrack__80203F28.c: nw4r_snd_SeqTrack_ctor. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 80203F28 size 0x90 likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Constructor of a sequence track: closed, without a player or notes. */
extern "C" SeqTrack* nw4r_snd_SeqTrack_ctor(SeqTrack* self) {
    self->mOpenFlag = false;
    SetVtable(self, nw4r_snd_SeqTrack_vtable);
    SeqTrack::ParserTrackParam& param = self->mParserTrackParam;
    param.lfoParam.Init();
    param.volume.InitValue(0);
    param.pan.InitValue(0);
    param.surroundPan.InitValue(0);
    self->mPlayer = NULL;
    self->mChannelList = NULL;
    self->InitParam();
    return self;
}
