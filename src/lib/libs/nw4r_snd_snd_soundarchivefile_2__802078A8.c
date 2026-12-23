/* lib/libs/nw4r_snd_snd_soundarchivefile_2__802078A8.c: ReadWaveSoundInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive13WaveSoundInfo. Belongs to lib/libs/nw4r_snd_snd_soundarchivefile_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802078A8 size 0xD4 likely: RSAR INFO tables via GetDataRefAddress */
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
/* Finds the data of a wave sound. Returns NULL if the sound does not exist or is of another kind. */
inline const SoundArchiveFile::WaveSoundInfo* GetWaveSoundInfo(const SoundArchiveFileReader* reader, u32 soundId) {
    if (reader->GetSoundType(soundId) != SOUND_TYPE_WAVE) {
        return NULL;
    }
    SoundArchiveFile::SoundInfoOffset reference;
    if (!reader->impl_GetSoundInfoOffset(soundId, &reference)) {
        return NULL;
    }
    return ResolveReference<SoundArchiveFile::WaveSoundInfo>(reference, reader->mInfo);
}

/* Reads what only wave sounds have: the number of the sound inside its file and its priority.
 * The release priority flag exists since version 1.3 of the file. */
extern "C" bool ReadWaveSoundInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive13WaveSoundInfo(const SoundArchiveFileReader* self, u32 soundId, SoundArchive::WaveSoundInfo* info) {
    const SoundArchiveFile::WaveSoundInfo* source = GetWaveSoundInfo(self, soundId);
    if (source == NULL) {
        return false;
    }
    info->subNo = source->subNo;
    info->channelPriority = source->channelPriority;
    if (self->GetVersion() >= NW4R_FILE_VERSION(1, 3)) {
        info->releasePriorityFixFlag = source->releasePriorityFix != 0;
    } else {
        info->releasePriorityFixFlag = false;
    }
    return true;
}
