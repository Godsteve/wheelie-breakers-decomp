/* lib/libs/nw4r_snd_snd_soundarchivefile_2__8020748C.c: ReadSoundInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive9SoundInfo. Belongs to lib/libs/nw4r_snd_snd_soundarchivefile_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020748C size 0x128 likely: RSAR INFO tables via GetDataRefAddress */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* what all kinds of sounds have in common, as it stands in the file */
struct SoundCommonInfo {
    u32 stringId;                                         // 0x0
    u32 fileId;                                           // 0x4
    u32 playerId;                                         // 0x8
    Util::DataRef<SoundArchive::Sound3DParam, void, void, void> param3dRef; // 0xC
    u8 volume;                                            // 0x14
    u8 playerPriority;                                    // 0x15
    u8 soundType;                                         // 0x16
    u8 remoteFilter;                                      // 0x17
    SoundArchiveFile::SoundInfoOffset soundInfoRef;       // 0x18
    u32 userParam[2];                                     // 0x20
    u8 panMode;                                           // 0x28: since version 1.2
    u8 panCurve;                                          // 0x29: since version 1.2
    u8 actorPlayerId;                                     // 0x2A
};
typedef Util::Table<Util::DataRef<SoundCommonInfo, void, void, void> > SoundTable;

/* Finds the description of a sound, or NULL if there is no sound with this number. Before version 1.1 the table
 * always held offsets, so the kind of reference is not looked at. */
inline const SoundCommonInfo* GetSoundInfo(const SoundArchiveFileReader* reader, u32 soundId) {
    const SoundTable* table = static_cast<const SoundTable*>(Util::GetDataRefAddress0(reader->mInfo->soundTableRef, reader->mInfo));
    if (table == NULL) {
        return NULL;
    }
    if (soundId >= table->count) {
        return NULL;
    }
    if (reader->GetVersion() >= NW4R_FILE_VERSION(1, 1)) {
        return Util::GetDataRefAddress0(table->items[soundId], reader->mInfo);
    }
    const Util::DataRef<SoundCommonInfo, void, void, void>& reference = table->items[soundId];
    return (const SoundCommonInfo*)(reference.value + (u32)reader->mInfo);
}

/* Reads what is the same for all kinds of sounds. Old files know nothing about panning, they get the values that the
 * library used in those days. Returns false if the sound does not exist. */
extern "C" bool ReadSoundInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(const SoundArchiveFileReader* self, u32 soundId, SoundArchive::SoundInfo* info) {
    const SoundCommonInfo* source = GetSoundInfo(self, soundId);
    if (source == NULL) {
        return false;
    }
    info->fileId = source->fileId;
    info->playerId = source->playerId;
    info->actorPlayerIndex = source->actorPlayerId;
    info->playerPriority = source->playerPriority;
    info->volume = source->volume;
    info->remoteFilter = source->remoteFilter;
    if (self->GetVersion() >= NW4R_FILE_VERSION(1, 2)) {
        info->panMode = static_cast<PanMode>(source->panMode);
        info->panCurve = static_cast<PanCurve>(source->panCurve);
    } else {
        info->panMode = static_cast<PanMode>(1); /* only the balance between left and right */
        info->panCurve = static_cast<PanCurve>(0); /* square root */
    }
    return true;
}
