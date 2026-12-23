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
