/* lib/libs/nw4r_snd_snd_soundarchive_3__80206DE8.c: detail_OpenFileStream__Q34nw4r3snd12SoundArchiveCFUlPvi. Belongs to lib/libs/nw4r_snd_snd_soundarchive_3.c, kept apart because its declarations differ from its neighbours'. */
/* 80206DE8 size 0x228 likely: vtable 802A3320, forwards to SoundArchiveFileReader */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

struct GroupInfo {
    u32 itemCount;           // 0x0
    const char* extFilePath; // 0x4
    u32 offset;              // 0x8
    u32 size;                // 0xC
    u32 waveDataOffset;      // 0x10
    u32 waveDataSize;        // 0x14
};
extern "C" {
u32 strlen(const char* text);
char* strncpy(char* to, const char* from, u32 size);
char* strncat(char* to, const char* from, u32 size);
bool ReadFileInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive8FileInfo(const SoundArchiveFileReader* self, u32 id, SoundArchive::FileInfo* info);
bool ReadFilePos__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlUlPQ44nw4r3snd12SoundArchive7FilePos(const SoundArchiveFileReader* self, u32 id, u32 posId, SoundArchive::FilePos* pos);
bool ReadGroupInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive9GroupInfo(const SoundArchiveFileReader* self, u32 id, GroupInfo* info);
bool ReadGroupItemInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlUlPQ44nw4r3snd12SoundArchive13GroupItemInfo(const SoundArchiveFileReader* self, u32 groupId, u32 itemId,
                                                                                                                SoundArchive::GroupItemInfo* info);
}
/* Opens a file outside of the archive. A path that does not start with '/' counts from the folder that was set for
 * the archive. Returns NULL if the complete path gets too long. */
inline ut::FileStream* OpenExternalFile(const SoundArchive* archive, void* buffer, int bufferSize, const char* path, u32 offset, u32 size) {
    char fullPath[256];
    const char* completePath;
    if (path[0] == '/') {
        completePath = path;
    } else {
        u32 pathLength = strlen(path);
        u32 rootLength = strlen(archive->mExtFileRoot);
        if (pathLength + rootLength >= sizeof(fullPath)) {
            return NULL;
        }
        strncpy(fullPath, archive->mExtFileRoot, rootLength + 1);
        strncat(fullPath, path, pathLength + 1);
        completePath = fullPath;
    }
    return archive->OpenExtStream(buffer, bufferSize, completePath, offset, size);
}
/* Opens a file of the archive for reading. It is either a file of its own on the disc, or a part of a group; and the
 * group in turn is either a file of its own or a part of the archive. buffer is the memory for the stream object. */
extern "C" ut::FileStream* detail_OpenFileStream__Q34nw4r3snd12SoundArchiveCFUlPvi(const SoundArchive* self, u32 fileId, void* buffer, int bufferSize) {
    SoundArchive::FileInfo fileInfo;
    if (!ReadFileInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive8FileInfo(self->mFileReader, fileId, &fileInfo)) {
        return NULL;
    }
    if (fileInfo.extFilePath != NULL) {
        return OpenExternalFile(self, buffer, bufferSize, fileInfo.extFilePath, 0, fileInfo.fileSize);
    }

    SoundArchive::FilePos position;
    if (!ReadFilePos__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlUlPQ44nw4r3snd12SoundArchive7FilePos(self->mFileReader, fileId, 0, &position)) {
        return NULL;
    }
    GroupInfo group;
    if (!ReadGroupInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlPQ44nw4r3snd12SoundArchive9GroupInfo(self->mFileReader, position.groupId, &group)) {
        return NULL;
    }
    SoundArchive::GroupItemInfo item;
    if (!ReadGroupItemInfo__Q44nw4r3snd6detail22SoundArchiveFileReaderCFUlUlPQ44nw4r3snd12SoundArchive13GroupItemInfo(self->mFileReader, position.groupId, position.index, &item)) {
        return NULL;
    }

    u32 offset = group.offset + item.offset;
    u32 size = item.size;
    if (group.extFilePath != NULL) {
        return OpenExternalFile(self, buffer, bufferSize, group.extFilePath, offset, size);
    }
    return self->OpenStream(buffer, bufferSize, offset, size);
}
