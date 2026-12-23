/* lib/libs/nw4r_snd_snd_soundarchiveplayer_3__8020A67C.c: nw4r_snd_SoundArchivePlayer_PrepareSeqImpl. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_3.c, kept apart because its declarations differ from its neighbours'. */
/* 8020A67C size 0x370 likely: vtable 802A3340, object order */
#include "wb/libs.h"

s32 GetFreeSize__Q44nw4r3snd6detail10PlayerHeapCFv(void *arg0);
s32 nw4r_snd_SoundArchivePlayer_detail_GetFileAddress(void *arg0, s32 arg1);
/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Prepares a sequence sound. The data comes from the caller, from memory or from the disc. When no tracks are
 * free, less important sequences are stopped. seqLabel can name a start position inside the data. */
extern "C" SoundStartable::StartResult nw4r_snd_SoundArchivePlayer_PrepareSeqImpl(SoundArchivePlayer* self, SeqSound* sound,
                                                                                  const SoundArchive::SoundInfo* soundInfo,
                                                                                  const SoundArchive::SeqSoundInfo* seqSoundInfo,
                                                                                  SoundStartable::StartInfo::StartOffsetType startType, int startOffset,
                                                                                  const void* externalSeqData, const char* seqLabel) {
    PlayerHeap* heap;
    const void* seqData = NULL;
    ulong seqOffset = 0;
    ut::FileStream* fileStream = NULL;
    ulong allocTrack = seqSoundInfo->allocTrack;

    /* the caller brought its own data */
    if (externalSeqData != NULL) {
        seqOffset = 0;
        seqData = static_cast<const u8*>(externalSeqData);
        SeqFileReader reader(seqData);
        if (seqLabel != NULL) {
            if (!reader.ReadOffsetByLabel(seqLabel, &seqOffset)) {
                return SoundStartable::START_ERR_INVALID_SEQ_START_LOCATION_LABEL;
            }
        }
        /* the data itself tells which tracks it needs */
        seqOffset = MmlParser::ParseAllocTrack(reader.GetBaseAddress(), seqOffset, &allocTrack);
    }

    if (seqData == NULL) {
        /* is the file of the archive already in memory? */
        seqData = nw4r_snd_SoundArchivePlayer_detail_GetFileAddress(self, soundInfo->fileId);
        seqOffset = seqSoundInfo->dataOffset;
        if (seqLabel != NULL) {
            SeqFileReader reader(seqData);
            if (!reader.ReadOffsetByLabel(seqLabel, &seqOffset)) {
                return SoundStartable::START_ERR_INVALID_SEQ_START_LOCATION_LABEL;
            }
        }
    }

    if (seqData == NULL) {
        /* not loaded: the sound needs a heap that is large enough for the file */
        heap = sound->mHeap;
        if (heap == NULL) {
            return SoundStartable::START_ERR_NOT_DATA_LOADED;
        }
        fileStream = self->mSoundArchive->detail_OpenFileStream(soundInfo->fileId, sound->mFileStreamBuffer, sizeof(sound->mFileStreamBuffer));
        if (fileStream == NULL) {
            return SoundStartable::START_ERR_CANNOT_OPEN_FILE;
        }
        u32 fileSize = fileStream->GetSize();
        if (GetFreeSize__Q44nw4r3snd6detail10PlayerHeapCFv(heap) < fileSize) {
            fileStream->Close();
            return SoundStartable::START_ERR_NOT_ENOUGH_PLAYER_HEAP;
        }
    }

    /* take the tracks */
    SeqPlayer::SetupResult result = sound->Setup(self->mSeqTrackAllocator, allocTrack, reinterpret_cast<NoteOnCallback*>(&self->mSeqCallback));
    while (result != SeqPlayer::SETUP_SUCCESS) {
        if (result == SeqPlayer::SETUP_ERR_CANNOT_ALLOCATE_TRACK) {
            /* stop the sound with the lowest priority to free its tracks */
            if (self->mSeqSoundManager.mPriorityList.GetSize() == 1) {
                if (fileStream != NULL) {
                    fileStream->Close();
                }
                return SoundStartable::START_ERR_NOT_ENOUGH_INSTANCE;
            }
            SeqSound* lowest = self->mSeqSoundManager.GetLowestPrioritySound();
            if (sound == lowest) {
                if (fileStream != NULL) {
                    fileStream->Close();
                }
                return SoundStartable::START_ERR_NOT_ENOUGH_INSTANCE;
            }
            nw4r_snd_BasicSound_Stop(lowest, 0);
            result = sound->Setup(self->mSeqTrackAllocator, allocTrack, reinterpret_cast<NoteOnCallback*>(&self->mSeqCallback));
        } else {
            return SoundStartable::START_ERR_UNKNOWN;
        }
    }

    /* settings from the archive */
    SetCommonSoundParam(sound, soundInfo);
    nw4r_snd_SeqSound_SetChannelPriority(sound, seqSoundInfo->channelPriority);
    nw4r_snd_SeqSound_SetReleasePriorityFix(sound, seqSoundInfo->releasePriorityFixFlag);
    nw4r_snd_SeqSound_SetSeqUserprocCallback(sound, self->userCommandCallback_, self->userCommandArg_);

    SeqPlayer::OffsetType seqStartType;
    /* sequences count in milliseconds or ticks; a sample number makes no sense here */
    switch (startType) {
    case SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC:
        seqStartType = SeqPlayer::OFFSET_TYPE_MILLISEC;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_TICK:
        seqStartType = SeqPlayer::OFFSET_TYPE_TICK;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_SAMPLE:
        seqStartType = SeqPlayer::OFFSET_TYPE_TICK;
        startOffset = 0;
        break;
    default:
        seqStartType = SeqPlayer::OFFSET_TYPE_TICK;
        startOffset = 0;
        break;
    }

    if (seqData != NULL) {
        SeqFileReader reader(seqData);
        /* data in memory */
        nw4r_snd_SeqSound_Prepare(sound, reader.GetBaseAddress(), seqOffset, seqStartType, startOffset);
    } else {
        /* data on the disc */
        nw4r_snd_SeqSound_Prepare_fileStream(sound, fileStream, seqOffset, seqStartType, startOffset);
    }
    return SoundStartable::START_SUCCESS;
}
