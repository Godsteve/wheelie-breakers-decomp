/* lib/libs/nw4r_snd_snd_soundarchiveplayer_3__8020A9EC.c: nw4r_snd_SoundArchivePlayer_PrepareStrmImpl. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_3.c, kept apart because its declarations differ from its neighbours'. */
/* 8020A9EC size 0x1B8 likely: vtable 802A3340, object order */
#include "wb/libs.h"

s32 nw4r_snd_StrmSound_Prepare(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Prepares a stream, a long sound that is read from the disc while it plays. When no buffers are free, less
 * important streams are stopped. */
extern "C" SoundStartable::StartResult nw4r_snd_SoundArchivePlayer_PrepareStrmImpl(SoundArchivePlayer* self, StrmSound* sound,
                                                                                   const SoundArchive::SoundInfo* soundInfo,
                                                                                   const SoundArchive::StrmSoundInfo* strmSoundInfo,
                                                                                   SoundStartable::StartInfo::StartOffsetType startType, int startOffset) {
    /* take the buffers */
    StrmPlayer::SetupResult result = sound->Setup(&self->mStrmBufferPool, strmSoundInfo->channelsToUse, strmSoundInfo->tracksToUse);
    while (result != StrmPlayer::SETUP_SUCCESS) {
        if (result == StrmPlayer::START_NO_BUFFER) {
            /* stop the sound with the lowest priority to free its buffer */
            if (self->mStrmSoundManager.mPriorityList.GetSize() == 1) {
                return SoundStartable::START_ERR_NOT_ENOUGH_INSTANCE;
            }
            StrmSound* lowest = self->mStrmSoundManager.GetLowestPrioritySound();
            if (sound == lowest) {
                return SoundStartable::START_ERR_NOT_ENOUGH_INSTANCE;
            }
            nw4r_snd_BasicSound_Stop(lowest, 0);
            result = sound->Setup(&self->mStrmBufferPool, strmSoundInfo->channelsToUse, strmSoundInfo->tracksToUse);
        } else {
            return SoundStartable::START_ERR_UNKNOWN;
        }
    }

    StrmPlayer::StartOffsetType strmStartType;
    /* streams count in milliseconds or samples; ticks make no sense here */
    switch (startType) {
    case SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC:
        strmStartType = StrmPlayer::START_OFFSET_TYPE_MILLISEC;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_TICK:
        strmStartType = StrmPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_SAMPLE:
        strmStartType = StrmPlayer::START_OFFSET_TYPE_SAMPLE;
        break;
    default:
        strmStartType = StrmPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;
    }

    /* open the file and start loading */
    ut::FileStream* fileStream = self->mSoundArchive->detail_OpenFileStream(soundInfo->fileId, sound->mFileStreamBuffer, sizeof(sound->mFileStreamBuffer));
    if (fileStream == NULL) {
        return SoundStartable::START_ERR_CANNOT_OPEN_FILE;
    }
    if (!nw4r_snd_StrmSound_Prepare(sound, strmStartType, startOffset, fileStream)) {
        return SoundStartable::START_ERR_UNKNOWN;
    }
    SetCommonSoundParam(sound, soundInfo);
    return SoundStartable::START_SUCCESS;
}
