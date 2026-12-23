/* lib/libs/nw4r_snd_snd_dvdsoundarchive__801FE124.c: Open__Q34nw4r3snd15DvdSoundArchiveFPCc. Belongs to lib/libs/nw4r_snd_snd_dvdsoundarchive.c, kept apart because its declarations differ from its neighbours'. */
/* 801FE124 size 0x14C likely: vtable 802A2F00 slot order */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
typedef unsigned long ulong;     /* the library's own 32-bit type; it is part of the symbol names */

struct DVDFileInfo {
    u8 data[0x3C];
};

extern "C" {
s32 DVDConvertPathToEntrynum(const char* path);
s32 DVDFastOpen(s32 entrynum, DVDFileInfo* fileInfo);
s32 DVDReadPrio(DVDFileInfo* fileInfo, void* buffer, s32 length, s32 offset, s32 priority);
s32 DVDClose(DVDFileInfo* fileInfo);
u32 strlen(const char* text);
char* strncpy(char* dst, const char* src, u32 size);
}

inline void* operator new(ulong, void* p) { return p; }

namespace nw4r {
namespace ut {
class FileStream;

/* The parts of the disc streams that are used here. */
class DvdFileStream {
public:
    void Seek(long offset, ulong origin);

    const void* mVirtualTable;      // 0x00
    u8 unk04[0x6C];                 // 0x04
};
class DvdLockedFileStream : public DvdFileStream {
public:
    DvdLockedFileStream(long entrynum);
    DvdLockedFileStream(const DVDFileInfo* fileInfo, bool autoClose);
};
} // namespace ut

namespace snd {
namespace detail {
class SoundArchiveFileReader {
public:
    void Init(const void* header);

    u8 unk00[0x44];
};
} // namespace detail

class SoundArchive {
public:
    virtual ~SoundArchive();
    void Setup(detail::SoundArchiveFileReader* reader);
    void Shutdown();
    void SetExternalFileRoot(const char* path);

    detail::SoundArchiveFileReader* mReader;    // 0x004
    char mExternalFileRoot[0x100];              // 0x008
};

/* A sound archive that is read from the disc piece by piece. */
class DvdSoundArchive : public SoundArchive {
public:
    virtual int detail_GetRequiredStreamBufferSize() const;
    virtual ~DvdSoundArchive();
    bool Open(const char* path);
    ut::FileStream* OpenStream(void* buffer, int size, ulong offset, ulong length) const;
    ut::FileStream* OpenExtStream(void* buffer, int size, const char* path, ulong offset, ulong length) const;

private:
    class ArchiveStream;

    bool OpenEntry(s32 entrynum);
    bool LoadFileHeader();

    detail::SoundArchiveFileReader mFileReader; // 0x108
    DVDFileInfo mFileInfo;                      // 0x14C
    bool mOpen;                                 // 0x188
};

#define DVD_PRIORITY_MEDIUM 2
#define HEADER_SIZE         0x28      /* what the file says about itself */
#define HEADER_READ_SIZE    0x40      /* the same in whole disc blocks of 32 bytes */
#define PATH_LENGTH_MAX     256

/* Reads the first block of the archive, which says where everything else lies. */
inline bool DvdSoundArchive::LoadFileHeader() {
    u8 memory[HEADER_SIZE + 2 * 32];
    void* header = (void*)(((u32)memory + 31) & ~31);     /* the disc drive needs a 32-byte boundary */
    u32 bytesRead = DVDReadPrio(&mFileInfo, header, HEADER_READ_SIZE, 0, DVD_PRIORITY_MEDIUM);

    if (bytesRead != HEADER_READ_SIZE) {
        return false;
    }
    mFileReader.Init(header);
    Setup(&mFileReader);
    return true;
}

/* Opens the archive by its number in the file table of the disc and reads its header. */
inline bool DvdSoundArchive::OpenEntry(s32 entrynum) {
    if (!DVDFastOpen(entrynum, &mFileInfo)) {
        return false;
    }
    mOpen = true;
    return LoadFileHeader();
}

/* Opens an archive on the disc. Sound files outside of it are looked for in the same folder. */
bool DvdSoundArchive::Open(const char* path) {
    s32 entrynum = DVDConvertPathToEntrynum(path);
    char folder[PATH_LENGTH_MAX];
    int i;

    if (entrynum < 0) {
        return false;
    }
    if (!OpenEntry(entrynum)) {
        return false;
    }

    for (i = strlen(path) - 1; i >= 0; i--) {
        if (path[i] == '/' || path[i] == '\\') {
            if (i >= PATH_LENGTH_MAX) {
                return false;
            }
            strncpy(folder, path, i);
            folder[i] = '\0';
            SetExternalFileRoot(folder);
            break;
        }
    }
    return true;
}

} // namespace snd
} // namespace nw4r
