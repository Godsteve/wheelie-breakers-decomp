/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
#include "wb/lib_r4g.h"

using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Takes a channel from the pool together with the voice that will play it.
   Returns NULL when either has run out. */
extern "C" Channel* nw4r_snd_Channel_AllocChannel(int channels, int voices, int priority, Channel::ChannelCallback callback, u32 callbackArg) {
    Channel* channel = ChannelManager::GetInstance().Alloc();
    if (channel == NULL) {
        return NULL;
    }

    channel->mAllocFlag = true;

    Voice* voice = VoiceManager::GetInstance().AllocVoice(channels, voices, priority, Channel::VoiceCallbackFunc, channel);
    if (voice == NULL) {
        ChannelManager::GetInstance().Free(channel);
        return NULL;
    }

    channel->mVoice = voice;
    channel->InitParam(callback, callbackArg);
    return channel;
}
