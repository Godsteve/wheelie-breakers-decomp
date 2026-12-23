/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" const void* const nw4r_snd_PlayerHeap_vtable[];

/* Creates an empty heap: it belongs to no sound and no player, and it has no memory until Create is called. */
extern "C" PlayerHeap* __ct__Q44nw4r3snd6detail10PlayerHeapFv(PlayerHeap* self) {
    SetVtable(self, nw4r_snd_PlayerHeap_vtable);
    self->mSound = NULL;
    self->mPlayer = NULL;
    self->firstByte_ = NULL;
    self->lastByte_ = NULL;
    self->blockAddress_ = NULL;
    InitNode(self->mNode);
    return self;
}
