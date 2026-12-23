/* lib/libs/nw4r_snd_snd_strmplayer__8020FB68.c: nw4r_snd_StrmPlayer_StrmHeaderLoadTask_Execute. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020FB68 size 0x50 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Loads the header of the stream file. Runs in the task thread; an error stops the stream later. */
extern "C" void nw4r_snd_StrmPlayer_StrmHeaderLoadTask_Execute(StrmPlayer::StrmHeaderLoadTask* self) {
    if (!self->strmPlayer->LoadHeader(self->fileStream, self->startOffsetType, self->startOffset)) {
        self->strmPlayer->SetTaskErrorFlag();
    }
}
