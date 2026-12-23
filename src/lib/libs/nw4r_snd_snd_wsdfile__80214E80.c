/* lib/libs/nw4r_snd_snd_wsdfile__80214E80.c: ReadWaveInfo__Q44nw4r3snd6detail13WsdFileReaderCFiPQ44nw4r3snd6detail8WaveInfoPCv. Belongs to lib/libs/nw4r_snd_snd_wsdfile.c, kept apart because its declarations differ from its neighbours'. */
/* 80214E80 size 0xF4 likely: RWSD parsing */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
namespace nw4r {
namespace snd {
namespace detail {

struct WaveInfo; /* format, sample rate, loop and channels of one wave */

struct WaveFile {
    struct FileHeader; /* start of a file with a single wave */
    struct WaveInfo;   /* its description block */
};

/* Reader for a file that holds many waves. */
class WaveArchiveReader {
public:
    explicit WaveArchiveReader(const void *file);
    const WaveFile::FileHeader *GetWaveFile(int index) const; /* NULL when the index is too large */

private:
    const void *header;     /* 0x0 */
    const void *tableBlock; /* 0x4 */
    const void *dataBlock;  /* 0x8 */
};

/* Reader for the description of one wave. */
class WaveFileReader {
public:
    explicit WaveFileReader(const WaveFile::FileHeader *file);
    explicit WaveFileReader(const WaveFile::WaveInfo *description);
    bool ReadWaveInfo(WaveInfo *info, const void *samples) const;

private:
    const WaveFile::WaveInfo *description; /* 0x0 */
};

/* Reader for a file of wave sounds (short effects). */
class WsdFileReader {
public:
    bool ReadWaveInfo(int index, WaveInfo *info, const void *waveData) const;

private:
    enum { FILE_VERSION_1_1 = 0x0101 };

    struct Header {
        u32 signature; /* 0x0 */
        u16 byteOrder; /* 0x4 */
        u16 version;   /* 0x6 */
    };
    /* The offsets count from the start of the block. */
    struct WaveBlock {
        u32 kind;       /* 0x0 */
        u32 size;       /* 0x4 */
        u32 waveCount;  /* 0x8 */
        u32 offsets[1]; /* 0xC */
    };
    /* Files older than version 1.1 do not store the number of waves. */
    struct OldWaveBlock {
        u32 kind;       /* 0x0 */
        u32 size;       /* 0x4 */
        u32 offsets[1]; /* 0x8 */
    };

    const Header *header;       /* 0x0 */
    const void *dataBlock;      /* 0x4 */
    const WaveBlock *waveBlock; /* 0x8: NULL when the waves have an archive of their own */
};

/* The files hold offsets instead of pointers. */
static inline const void *AddOffset(const void *base, u32 offset) {
    return (const void *)(offset + (u32)base);
}

/* Reads the description of one wave that belongs to these sounds. Where it is found depends on the file: in a
 * separate wave archive at waveData, or in a block of this file, which then also gives the samples' offsets
 * into waveData. Returns false when there is no such wave. */
bool WsdFileReader::ReadWaveInfo(int index, WaveInfo *info, const void *waveData) const {
    if (waveBlock == NULL) {
        WaveArchiveReader archive(waveData);
        const WaveFile::FileHeader *file = archive.GetWaveFile(index);
        if (file == NULL) {
            return false;
        }

        /* A complete wave file knows where its own samples are. */
        WaveFileReader reader(file);
        return reader.ReadWaveInfo(info, NULL);
    }

    const WaveFile::WaveInfo *description;
    if (header->version >= FILE_VERSION_1_1) {
        if (index >= waveBlock->waveCount) {
            return false;
        }
        description = (const WaveFile::WaveInfo *)AddOffset(waveBlock, waveBlock->offsets[index]);
    } else {
        const OldWaveBlock *oldBlock = (const OldWaveBlock *)waveBlock;
        description = (const WaveFile::WaveInfo *)AddOffset(oldBlock, oldBlock->offsets[index]);
    }

    WaveFileReader reader(description);
    return reader.ReadWaveInfo(info, waveData);
}

} // namespace detail
} // namespace snd
} // namespace nw4r
