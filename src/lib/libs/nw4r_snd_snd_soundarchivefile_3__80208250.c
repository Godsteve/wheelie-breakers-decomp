/* lib/libs/nw4r_snd_snd_soundarchivefile_3__80208250.c: impl_GetSoundInfoOffset__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ54nw4r3snd6detail4Util165DataRef<v,Q54nw4r3snd6detail16SoundArchiveFile12SeqSoundInfo,Q54nw4r3snd6detail16SoundArchiveFile13StrmSoundInfo,Q54nw4r3snd6detail16SoundArchiveFile13WaveSoundInfo>. Belongs to lib/libs/nw4r_snd_snd_soundarchivefile_3.c, kept apart because its declarations differ from its neighbours'. */
/* 80208250 size 0x100 likely: RSAR INFO tables via GetDataRefAddress */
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

/* Finds out where the data that only this kind of sound has (sequence, stream or wave) stands in the file.
 * Before version 1.1 this data came straight behind a shorter common part, without a reference of its own. */
bool SoundArchiveFileReader::impl_GetSoundInfoOffset(ulong soundId, SoundArchiveFile::SoundInfoOffset* reference) const {
    static const u32 OLD_COMMON_INFO_SIZE = 0x1C;

    const SoundTable* table = static_cast<const SoundTable*>(Util::GetDataRefAddress0(mInfo->soundTableRef, mInfo));
    if (table == NULL) {
        return false;
    }
    if (soundId >= table->count) {
        return false;
    }
    if (GetVersion() >= NW4R_FILE_VERSION(1, 1)) {
        const SoundCommonInfo* info = Util::GetDataRefAddress0(table->items[soundId], mInfo);
        if (info == NULL) {
            return false;
        }
        *reference = info->soundInfoRef;
        return true;
    }
    SoundArchiveFile::SoundInfoOffset oldReference;
    oldReference.refType = table->items[soundId].refType;
    oldReference.dataType = table->items[soundId].dataType;
    oldReference.value = table->items[soundId].value + OLD_COMMON_INFO_SIZE;
    *reference = oldReference;
    return true;
}
