/* lib/libs/nw4r_snd_snd_strmplayer__8020FBBC.c: nw4r_snd_StrmPlayer_StrmHeaderLoadTask_OnCancel. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020FBBC size 0xA8 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Cancels the header task while it runs. The player is told, and the file stops reading if it can. */
extern "C" void nw4r_snd_StrmPlayer_StrmHeaderLoadTask_OnCancel(StrmPlayer::StrmHeaderLoadTask* self) {
    self->strmPlayer->SetTaskCancelFlag();

    if (self->fileStream != NULL && self->fileStream->CanCancel()) {
        if (self->fileStream->CanAsync()) {
            self->fileStream->CancelAsync(NULL, NULL);
        } else {
            self->fileStream->Cancel();
        }
    }
}
