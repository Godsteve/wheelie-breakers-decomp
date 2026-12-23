/* lib/libs/nw4r_snd_snd_channel__801FCD04.c: nw4r_snd_ChannelManager_UpdateAllChannel. Belongs to lib/libs/nw4r_snd_snd_channel.c, kept apart because its declarations differ from its neighbours'. */
/* 801FCD04 size 0x54 likely: object order, envelope/LFO/voice use */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Updates every channel in use. The next element is read first, because a channel can remove itself from the
 * list. */
extern "C" void nw4r_snd_ChannelManager_UpdateAllChannel(ChannelManager* self) {
    for (ChannelList::Iterator it = self->mChannelList.GetBeginIter(); it != self->mChannelList.GetEndIter();) {
        ChannelList::Iterator curr = it++;
        curr->Update(true);
    }
}
