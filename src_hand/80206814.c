/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" const void* const nw4r_snd_Sound3DManager_vtable[];
extern "C" u8 lbl_80377F94[]; /* the default engine */
extern "C" Sound3DManager* nw4r_snd_Sound3DManager_ctor(Sound3DManager* self) {
    self->vtable = nw4r_snd_Sound3DManager_vtable;
    self->vtable2 = nw4r_snd_Sound3DManager_vtable + 6;
    self->mParamPool.mNext = NULL;
    InitList(&self->listeners_);
    self->positionalEngine_ = (Sound3DEngine*)lbl_80377F94;
    self->mMaxPriorityReduction = 32;
    self->mPanRange = 0.9f;
    self->soundSpeed_ = 0.0f;
    return self;
}
