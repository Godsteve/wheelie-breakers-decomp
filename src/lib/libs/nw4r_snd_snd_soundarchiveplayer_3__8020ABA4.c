/* lib/libs/nw4r_snd_snd_soundarchiveplayer_3__8020ABA4.c: nw4r_snd_SoundArchivePlayer_PrepareWaveSoundImpl. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_3.c, kept apart because its declarations differ from its neighbours'. */
/* 8020ABA4 size 0x140 likely: vtable 802A3340, object order */
#include "wb/libs.h"

s32 nw4r_snd_SoundArchivePlayer_detail_GetFileAddress(void *arg0, s32 arg1);
s32 nw4r_snd_WaveSound_Prepare(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg_sp0);
/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Prepares a wave sound, a short sound whose data must already be in memory. */
extern "C" SoundStartable::StartResult nw4r_snd_SoundArchivePlayer_PrepareWaveSoundImpl(SoundArchivePlayer* self, WaveSound* sound,
                                                                                        const SoundArchive::SoundInfo* soundInfo,
                                                                                        const SoundArchive::WaveSoundInfo* waveSoundInfo,
                                                                                        SoundStartable::StartInfo::StartOffsetType startType, int startOffset) {
    const void* wsdData = nw4r_snd_SoundArchivePlayer_detail_GetFileAddress(self, soundInfo->fileId);
    if (wsdData == NULL) {
        return SoundStartable::START_ERR_NOT_DATA_LOADED;
    }

    WsdPlayer::StartOffsetType wsdStartType;
    /* wave sounds count in milliseconds or samples; ticks make no sense here */
    switch (startType) {
    case SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC:
        wsdStartType = WsdPlayer::START_OFFSET_TYPE_MILLISEC;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_TICK:
        wsdStartType = WsdPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_SAMPLE:
        wsdStartType = WsdPlayer::START_OFFSET_TYPE_SAMPLE;
        break;
    default:
        wsdStartType = WsdPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;
    }

    if (!nw4r_snd_WaveSound_Prepare(sound, wsdData, waveSoundInfo->subNo, wsdStartType, startOffset,
                                    reinterpret_cast<const WsdPlayer::WsdCallback*>(&self->mWsdCallback), soundInfo->fileId)) {
        return SoundStartable::START_ERR_UNKNOWN;
    }
    /* settings from the archive */
    SetCommonSoundParam(sound, soundInfo);
    nw4r_snd_WaveSound_SetChannelPriority(sound, waveSoundInfo->channelPriority);
    nw4r_snd_WaveSound_SetReleasePriorityFix(sound, waveSoundInfo->releasePriorityFixFlag);
    return SoundStartable::START_SUCCESS;
}
