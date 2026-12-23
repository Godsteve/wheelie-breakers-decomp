/* lib/libs/nw4r_snd_snd_strmfile_2__8020D1C0.c: ReadAdpcmInfo__Q44nw4r3snd6detail14StrmFileLoaderCFPQ34nw4r3snd10AdpcmParamPQ44nw4r3snd6detail14AdpcmLoopParami. Belongs to lib/libs/nw4r_snd_snd_strmfile_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020D1C0 size 0x190 likely: RSTM file parsing */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* the blocks of a stream file; every reference counts from the start of the reference list in the head block */
struct ChannelTable {
    u8 channelCount;                               // 0x0
    Util::DataRef<void, void, void, void> refs[1]; // 0x4
};
struct TrackTable {
    u8 trackCount;                                 // 0x0
    u8 trackDataType;                              // 0x1
    Util::DataRef<void, void, void, void> refs[1]; // 0x4
};
struct StreamDataInfo {
    u8 format;               // 0x0: 0 = PCM8, 1 = PCM16, 2 = ADPCM
    u8 loopFlag;             // 0x1
    u8 channelCount;         // 0x2
    u8 sampleRateHigh;       // 0x3: bits 16 to 23 of the sample rate
    u16 sampleRateLow;       // 0x4
    u16 blockHeaderOffset;   // 0x6
    u32 loopStart;           // 0x8
    u32 loopEnd;             // 0xC
    u32 dataOffset;          // 0x10
    u32 blockCount;          // 0x14
    u32 blockSize;           // 0x18
    u32 blockSamples;        // 0x1C
    u32 lastBlockSize;       // 0x20
    u32 lastBlockSamples;    // 0x24
    u32 lastBlockPaddedSize; // 0x28
    u32 adpcmDataInterval;   // 0x2C
    u32 adpcmDataSize;       // 0x30
};
struct HeadReferences {
    Util::DataRef<StreamDataInfo, void, void, void> streamInfo; // 0x0
    Util::DataRef<TrackTable, void, void, void> trackTable;     // 0x8
    Util::DataRef<ChannelTable, void, void, void> channelTable; // 0x10
};
struct HeadBlock {
    u32 kind;                  // 0x0: "HEAD"
    u32 size;                  // 0x4
    HeadReferences references; // 0x8
};

struct ChannelInfo {
    Util::DataRef<AdpcmInfo, void, void, void> adpcmRef; // 0x0
};
enum { FILE_FORMAT_ADPCM = 2 };

inline const HeadReferences* GetReferences(const StrmFileReader& reader) { return &static_cast<const HeadBlock*>(reader.mHeadBlock)->references; }

/* Reads the decoder values of one channel. A stream that is not ADPCM, or a channel that does not exist, is no error:
 * then nothing is written. Returns false only if no file is loaded. */
extern "C" bool ReadAdpcmInfo__Q44nw4r3snd6detail14StrmFileLoaderCFPQ34nw4r3snd10AdpcmParamPQ44nw4r3snd6detail14AdpcmLoopParami(
    const StrmFileLoader* self, AdpcmParam* param, AdpcmLoopParam* loopParam, int channel) {
    if (self->mReader.mHeader == NULL) {
        return false;
    }
    const StreamDataInfo* streamInfo = Util::GetDataRefAddress0(GetReferences(self->mReader)->streamInfo, GetReferences(self->mReader));
    if (streamInfo->format == FILE_FORMAT_ADPCM) {
        const ChannelTable* table = Util::GetDataRefAddress0(GetReferences(self->mReader)->channelTable, GetReferences(self->mReader));
        if (channel < table->channelCount) {
            const ChannelInfo* channelInfo = static_cast<const ChannelInfo*>(Util::GetDataRefAddress0(table->refs[channel], GetReferences(self->mReader)));
            const AdpcmInfo* adpcmInfo = Util::GetDataRefAddress0(channelInfo->adpcmRef, GetReferences(self->mReader));
            *param = adpcmInfo->param;
            *loopParam = adpcmInfo->loopParam;
        }
    }
    return true;
}
