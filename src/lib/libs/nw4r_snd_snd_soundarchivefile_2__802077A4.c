/* lib/libs/nw4r_snd_snd_soundarchivefile_2__802077A4.c: ReadStrmSoundInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive13StrmSoundInfo. Belongs to lib/libs/nw4r_snd_snd_soundarchivefile_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802077A4 size 0x104 likely: RSAR INFO tables via GetDataRefAddress */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

template <typename T> inline const T* ResolveReference(const SoundArchiveFile::SoundInfoOffset& reference, const void* base) {
    return static_cast<const T*>(Util::GetDataRefAddressImpl(static_cast<Util::RefType>(reference.refType), reference.value, base));
}
/* Finds the data of a stream sound. Returns NULL if the sound does not exist or is of another kind. */
inline const SoundArchiveFile::StrmSoundInfo* GetStrmSoundInfo(const SoundArchiveFileReader* reader, u32 soundId) {
    if (reader->GetSoundType(soundId) != SOUND_TYPE_STRM) {
        return NULL;
    }
    SoundArchiveFile::SoundInfoOffset reference;
    if (!reader->impl_GetSoundInfoOffset(soundId, &reference)) {
        return NULL;
    }
    return ResolveReference<SoundArchiveFile::StrmSoundInfo>(reference, reader->mInfo);
}

/* Reads what only streams have. Since version 1.4 the file holds the number of channels. Before that it held one bit
 * per channel: the bits are counted here, and they must not have a gap. */
extern "C" bool ReadStrmSoundInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive13StrmSoundInfo(const SoundArchiveFileReader* self, u32 soundId, SoundArchive::StrmSoundInfo* info) {
    const SoundArchiveFile::StrmSoundInfo* source = GetStrmSoundInfo(self, soundId);
    if (source == NULL) {
        return false;
    }
    info->startPosition = source->startPosition;
    info->tracksToUse = source->tracksToUse;
    if (self->GetVersion() >= NW4R_FILE_VERSION(1, 4)) {
        info->channelsToUse = source->channelsToUse;
    } else {
        info->channelsToUse = 0;
        for (u16 channelBits = source->channelsToUse; channelBits != 0; channelBits >>= 1) {
            if (channelBits & 1) {
                info->channelsToUse++;
            } else if (channelBits != 0) {
                return false;
            }
        }
    }
    return true;
}
