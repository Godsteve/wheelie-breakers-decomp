/* lib/libs/nw4r_snd_snd_soundarchiveplayer_2__8020998C.c: nw4r_snd_SoundArchivePlayer_detail_GetFileAddress. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020998C size 0x150 likely: vtable 802A3340, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
bool detail_ReadFileInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive8FileInfo(const SoundArchive* self, u32 id, SoundArchive::FileInfo* info);
bool detail_ReadFilePos__Q34nw4r3snd12SoundArchiveCFUlUlPQ44nw4r3snd12SoundArchive7FilePos(const SoundArchive* self, u32 fileId, u32 posId, SoundArchive::FilePos* pos);
bool detail_ReadGroupItemInfo__Q34nw4r3snd12SoundArchiveCFUlUlPQ44nw4r3snd12SoundArchive13GroupItemInfo(const SoundArchive* self, u32 groupId, u32 itemId,
                                                                                                    SoundArchive::GroupItemInfo* info);
}
/* Address of a loaded group, or NULL if the group is not in memory. */
inline const void* GetGroupAddress(const SoundArchivePlayer* player, u32 groupId) {
    if (player->mGroupTable == NULL) {
        return NULL;
    }
    if (groupId >= player->mGroupTable->count) {
        return NULL;
    }
    return player->mGroupTable->items[groupId].address;
}
/* Searches a file of the sound archive in memory: first at the file manager of the game (if there is one), then in the
 * archive itself, and then in every loaded group. A file can be part of several groups; the first loaded one is taken.
 * Returns NULL if the file is not loaded. */
extern "C" const void* nw4r_snd_SoundArchivePlayer_detail_GetFileAddress(const SoundArchivePlayer* self, u32 fileId) {
    if (self->mFileManager != NULL) {
        const void* address = self->mFileManager->GetFileAddress(fileId);
        if (address != NULL) {
            return address;
        }
    }
    const void* address = self->mSoundArchive->detail_GetFileAddress(fileId);
    if (address != NULL) {
        return address;
    }

    SoundArchive::FileInfo fileInfo;
    if (!detail_ReadFileInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive8FileInfo(self->mSoundArchive, fileId, &fileInfo)) {
        return NULL;
    }
    for (u32 i = 0; i < fileInfo.filePosCount; i++) {
        SoundArchive::FilePos position;
        if (!detail_ReadFilePos__Q34nw4r3snd12SoundArchiveCFUlUlPQ44nw4r3snd12SoundArchive7FilePos(self->mSoundArchive, fileId, i, &position)) {
            continue;
        }
        const void* group = GetGroupAddress(self, position.groupId);
        if (group == NULL) {
            continue;
        }
        SoundArchive::GroupItemInfo item;
        if (!detail_ReadGroupItemInfo__Q34nw4r3snd12SoundArchiveCFUlUlPQ44nw4r3snd12SoundArchive13GroupItemInfo(self->mSoundArchive, position.groupId, position.index, &item)) {
            continue;
        }
        return ut::AddOffsetToPtr(group, item.offset);
    }
    return NULL;
}
