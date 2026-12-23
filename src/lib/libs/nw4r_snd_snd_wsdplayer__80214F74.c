/* lib/libs/nw4r_snd_snd_wsdplayer__80214F74.c: nw4r_snd_WsdPlayer_ctor. Belongs to lib/libs/nw4r_snd_snd_wsdplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80214F74 size 0x6C likely: vtable 802A3518, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Constructor of the player for wave sounds. Nothing is playing. */
extern "C" WsdPlayer* nw4r_snd_WsdPlayer_ctor(WsdPlayer* self) {
    nw4r_snd_BasicPlayer_ctor(self);
    InitNode(self->mDisposeCallbackLink);
    InitNode(self->node);
    SetPlayerVtables(self, nw4r_snd_WsdPlayer_vtable);
    self->mActiveFlag = false;
    self->mLfoParam.Init();
    return self;
}
