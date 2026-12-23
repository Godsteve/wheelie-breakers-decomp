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
