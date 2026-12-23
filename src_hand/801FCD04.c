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
