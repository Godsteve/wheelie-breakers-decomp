/* lib/libs/nw4r_snd_snd_soundarchivefile_2__802076C0.c: ReadSeqSoundInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive12SeqSoundInfo. Belongs to lib/libs/nw4r_snd_snd_soundarchivefile_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802076C0 size 0xE4 likely: RSAR INFO tables via GetDataRefAddress */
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
/* Finds the data of a sequence sound. Returns NULL if the sound does not exist or is of another kind. */
inline const SoundArchiveFile::SeqSoundInfo* GetSeqSoundInfo(const SoundArchiveFileReader* reader, u32 soundId) {
    if (reader->GetSoundType(soundId) != SOUND_TYPE_SEQ) {
        return NULL;
    }
    SoundArchiveFile::SoundInfoOffset reference;
    if (!reader->impl_GetSoundInfoOffset(soundId, &reference)) {
        return NULL;
    }
    return ResolveReference<SoundArchiveFile::SeqSoundInfo>(reference, reader->mInfo);
}

/* Reads what only sequences have: where the music starts in its file, its instruments and its tracks.
 * The release priority flag exists since version 1.3 of the file. */
extern "C" bool ReadSeqSoundInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive12SeqSoundInfo(const SoundArchiveFileReader* self, u32 soundId, SoundArchive::SeqSoundInfo* info) {
    const SoundArchiveFile::SeqSoundInfo* source = GetSeqSoundInfo(self, soundId);
    if (source == NULL) {
        return false;
    }
    info->dataOffset = source->dataOffset;
    info->bankId = source->bankId;
    info->channelPriority = source->channelPriority;
    info->allocTrack = source->allocTrack;
    if (self->GetVersion() >= NW4R_FILE_VERSION(1, 3)) {
        info->releasePriorityFixFlag = source->releasePriorityFix != 0;
    } else {
        info->releasePriorityFixFlag = false;
    }
    return true;
}
