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
