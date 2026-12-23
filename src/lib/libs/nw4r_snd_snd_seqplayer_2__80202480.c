/* lib/libs/nw4r_snd_snd_seqplayer_2__80202480.c: nw4r_snd_SeqPlayer_dtor. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80202480 size 0x17C likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Destructor. Stops the sequence first. */
extern "C" SeqPlayer* nw4r_snd_SeqPlayer_dtor(SeqPlayer* self, int inCharge) {
    if (self != NULL) {
        SetPlayerVtables(self, nw4r_snd_SeqPlayer_vtable);
        self->StopInline();
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
