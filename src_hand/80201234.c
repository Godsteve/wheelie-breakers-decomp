/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Constructor of a sequence track that understands the MML command language. */
extern "C" MmlSeqTrack* nw4r_snd_MmlSeqTrack_ctor(MmlSeqTrack* self) {
    nw4r_snd_SeqTrack_ctor(self);
    SetVtable(self, lbl_802A3178);
    return self;
}
