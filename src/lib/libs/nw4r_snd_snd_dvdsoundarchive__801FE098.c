/* lib/libs/nw4r_snd_snd_dvdsoundarchive__801FE098.c: __dt__Q34nw4r3snd15DvdSoundArchiveFv. Belongs to lib/libs/nw4r_snd_snd_dvdsoundarchive.c, kept apart because its declarations differ from its neighbours'. */
/* 801FE098 size 0x8C likely: vtable 802A2F00 slot order */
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

/* Closes the archive file if it is still open. */
DvdSoundArchive::~DvdSoundArchive() {
    if (mOpen) {
        DVDClose(&mFileInfo);
        mOpen = false;
    }
    Shutdown();
}

} // namespace snd
} // namespace nw4r
