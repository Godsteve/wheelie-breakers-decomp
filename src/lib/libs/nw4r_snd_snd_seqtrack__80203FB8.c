/* lib/libs/nw4r_snd_snd_seqtrack__80203FB8.c: nw4r_snd_SeqTrack_dtor. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 80203FB8 size 0x104 likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Destructor. Closes the track and releases its notes. */
extern "C" SeqTrack* nw4r_snd_SeqTrack_dtor(SeqTrack* self, int inCharge) {
    if (self != NULL) {
        SetVtable(self, nw4r_snd_SeqTrack_vtable);
        self->CloseInline();
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
