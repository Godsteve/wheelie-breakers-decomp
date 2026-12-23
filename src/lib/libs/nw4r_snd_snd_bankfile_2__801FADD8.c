/* lib/libs/nw4r_snd_snd_bankfile_2__801FADD8.c: ReadWaveInfo__Q44nw4r3snd6detail14BankFileReaderCFPQ44nw4r3snd6detail8WaveInfoRCQ54nw4r3snd6detail8InstInfo16WaveDataLocationPCvPPCQ44nw4r3snd6detail8WaveInfo. Belongs to lib/libs/nw4r_snd_snd_bankfile_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FADD8 size 0x254 likely: RBNK file parsing */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
typedef unsigned long ulong;     /* the library's own 32-bit type; it is part of the symbol names */

namespace nw4r {
namespace snd {

enum SampleFormat { SAMPLE_FORMAT_NONE };

namespace detail {

class Util {
public:
    /* A reference inside a file is either an address or an offset. */
    enum RefType { REFTYPE_ADDRESS, REFTYPE_OFFSET };

    template <typename T0, typename T1, typename T2, typename T3> struct DataRef {
        u8 refType;                     // 0x0
        u8 dataType;                    // 0x1: which of the four types it leads to
        u16 reserved;                   // 0x2
        u32 value;                      // 0x4
    };
    template <typename T> struct Table {
        u32 count;                      // 0x0
        T items[1];                     // 0x4
    };

    static const void* GetDataRefAddressImpl(RefType type, ulong value, const void* base);
};

struct WaveInfo {
    SampleFormat sampleFormat;          // 0x00
    bool loopFlag;                      // 0x04
    int channelCount;                   // 0x08
    int sampleRate;                     // 0x0C
    u32 loopStart;                      // 0x10
    u32 loopEnd;                        // 0x14
    struct {
        const void* dataAddress;
        u16 adpcm[24];
    } channel[2];                       // 0x18
};

namespace WaveFile {
struct FileHeader;
struct WaveInfo;
}

namespace BankFile {
struct InstParam {
    s32 waveIndex;                      // 0x00: or an address, see waveType
    u8 attack;                          // 0x04
    u8 decay;                           // 0x05
    u8 sustain;                         // 0x06
    u8 release;                         // 0x07
    u8 hold;                            // 0x08
    u8 waveType;                        // 0x09
    u8 keyReleaseMode;                     // 0x0A
    u8 exclusiveGroup;                 // 0x0B
    u8 originalKey;                     // 0x0C
    u8 volume;                          // 0x0D
    u8 pan;                             // 0x0E
    u8 reserved0F;                      // 0x0F
    f32 tune;                           // 0x10
};
struct RangeTable;
struct IndexTable;
typedef Util::DataRef<void, InstParam, RangeTable, IndexTable> DataRegion;
typedef Util::DataRef<WaveFile::WaveInfo, void, void, void> WaveRegion;

struct Header {
    u32 signature;                      // 0x00
    u16 byteOrder;                      // 0x04
    u16 version;                        // 0x06
    u32 fileSize;                       // 0x08
    u16 headerSize;                     // 0x0C
    u16 blockCount;                     // 0x0E
    u32 dataBlockOffset;                // 0x10
    u32 dataBlockSize;                  // 0x14
    u32 waveBlockOffset;                // 0x18
    u32 waveBlockSize;                  // 0x1C
};
struct DataBlock {
    u32 signature;                      // 0x0
    u32 size;                           // 0x4
    Util::Table<DataRegion> instTable;  // 0x8
};
struct WaveBlock {
    u32 signature;                      // 0x0
    u32 size;                           // 0x4
    Util::Table<WaveRegion> waveTable;  // 0x8
};
} // namespace BankFile

/* What a bank says about one instrument at one key and loudness. */
struct InstInfo {
    /* A game may supply its samples itself. */
    struct FindWaveCallback {
        virtual const WaveInfo* FindWave() = 0;
    };
    struct WaveDataLocation {
        enum Type { WAVE_FOUND_BY_INDEX, WAVE_FOUND_BY_ADDRESS, WAVE_FOUND_BY_CALLBACK };

        Type type;                      // 0x0
        union {
            s32 index;
            const WaveInfo* address;
            FindWaveCallback* callback;
        };                              // 0x4
    };
    enum KeyReleaseMode { NOTE_OFF_RELEASE, NOTE_OFF_IGNORE };

    WaveDataLocation waveDataLocation;  // 0x00
    u8 attack;                          // 0x08
    u8 hold;                            // 0x09
    u8 decay;                           // 0x0A
    u8 sustain;                         // 0x0B
    u8 release;                         // 0x0C
    KeyReleaseMode keyReleaseMode;            // 0x10
    u8 exclusiveGroup;                 // 0x14
    u8 originalKey;                     // 0x15
    u8 pan;                             // 0x16
    u8 volume;                          // 0x17
    f32 tune;                           // 0x18
};

/* Reads an instrument bank. */
class BankFileReader {
public:
    enum { DATATYPE_INSTPARAM = 1, DATATYPE_INVALID = 4 };

    explicit BankFileReader(const void* bankData);
    const BankFile::InstParam* GetInstParam(int program, int key, int velocity) const;
    bool ReadInstInfo(InstInfo* info, int program, int key, int velocity) const;
    bool ReadWaveInfo(WaveInfo* info, const InstInfo::WaveDataLocation& location, const void* waveData, const WaveInfo** found) const;
    const BankFile::DataRegion* GetReferenceToSubRegion(const BankFile::DataRegion* region, int value) const;

    const BankFile::Header* mHeader;        // 0x0
    const BankFile::DataBlock* mDataBlock;  // 0x4
    const BankFile::WaveBlock* mWaveBlock;  // 0x8
};

class WaveArchiveReader {
public:
    explicit WaveArchiveReader(const void* waveArchive);
    const WaveFile::FileHeader* GetWaveFile(int index) const;

    const void* mHeader;            // 0x0
    const void* mTableBlock;        // 0x4
    const void* mDataBlock;         // 0x8
};

class WaveFileReader {
public:
    explicit WaveFileReader(const WaveFile::FileHeader* header);
    explicit WaveFileReader(const WaveFile::WaveInfo* waveInfo);
    bool ReadWaveInfo(WaveInfo* info, const void* waveData) const;

    const WaveFile::WaveInfo* mWaveInfo;
};

/* Describes the sample of an instrument. When the description already existed
   in memory, "found" also receives its address. */
bool BankFileReader::ReadWaveInfo(WaveInfo* info, const InstInfo::WaveDataLocation& location, const void* waveData, const WaveInfo** found) const {
    if (found != NULL) {
        *found = NULL;
    }
    if (mHeader == NULL) {
        return false;
    }

    if (location.type == InstInfo::WaveDataLocation::WAVE_FOUND_BY_INDEX) {
        int index = location.index;

        if (mWaveBlock == NULL) {
            /* The bank does not describe its samples: they lie in a wave archive. */
            WaveArchiveReader archive(waveData);
            const WaveFile::FileHeader* waveFile = archive.GetWaveFile(index);

            if (waveFile == NULL) {
                return false;
            }

            WaveFileReader reader(waveFile);
            return reader.ReadWaveInfo(info, NULL);
        }

        if (index >= mWaveBlock->waveTable.count) {
            return false;
        }

        const BankFile::WaveRegion& region = mWaveBlock->waveTable.items[index];
        const WaveFile::WaveInfo* waveInfo = static_cast<const WaveFile::WaveInfo*>(
            Util::GetDataRefAddressImpl(static_cast<Util::RefType>(region.refType), region.value, &mWaveBlock->waveTable));

        if (waveInfo == NULL) {
            return false;
        }

        WaveFileReader reader(waveInfo);
        return reader.ReadWaveInfo(info, waveData);
    }

    if (location.type == InstInfo::WaveDataLocation::WAVE_FOUND_BY_ADDRESS) {
        if (location.address == NULL) {
            return false;
        }
        if (found != NULL) {
            *found = location.address;
        }
        *info = *location.address;
        return true;
    }

    if (location.type == InstInfo::WaveDataLocation::WAVE_FOUND_BY_CALLBACK) {
        const WaveInfo* waveInfo;

        if (location.callback == NULL) {
            return false;
        }
        waveInfo = location.callback->FindWave();
        if (waveInfo == NULL) {
            return false;
        }
        if (found != NULL) {
            *found = waveInfo;
        }
        *info = *waveInfo;
        return true;
    }

    return false;
}

} // namespace detail
} // namespace snd
} // namespace nw4r
