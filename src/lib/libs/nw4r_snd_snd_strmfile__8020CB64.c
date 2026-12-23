/* lib/libs/nw4r_snd_snd_strmfile__8020CB64.c: ReadStrmInfo__Q44nw4r3snd6detail14StrmFileReaderCFPQ54nw4r3snd6detail14StrmFileReader8StrmInfo. Belongs to lib/libs/nw4r_snd_snd_strmfile.c, kept apart because its declarations differ from its neighbours'. */
/* 8020CB64 size 0x114 likely: RSTM file parsing */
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

/* the numbers of the sample formats differ between the file and the player */
inline int GetSampleFormat(u8 fileFormat) {
    switch (fileFormat) {
    case 2:
        return SAMPLE_FORMAT_DSP_ADPCM;
    case 1:
        return SAMPLE_FORMAT_PCM_S16;
    case 0:
        return SAMPLE_FORMAT_PCM_S8;
    default:
        return SAMPLE_FORMAT_DSP_ADPCM;
    }
}
/* Copies the general data of the stream (format, loop, how it is cut into blocks) into a form that is easy to use. */
extern "C" bool ReadStrmInfo__Q44nw4r3snd6detail14StrmFileReaderCFPQ54nw4r3snd6detail14StrmFileReader8StrmInfo(const StrmFileReader* self, StrmFileReader::StrmInfo* info) {
    const HeadReferences* references = &static_cast<const HeadBlock*>(self->mHeadBlock)->references;
    const StreamDataInfo* source = Util::GetDataRefAddress0(references->streamInfo, references);
    info->format = GetSampleFormat(source->format);
    info->loopFlag = source->loopFlag != 0;
    info->numChannels = source->channelCount;
    info->sampleRate = (source->sampleRateHigh << 16) + source->sampleRateLow;
    info->blockHeaderOffset = source->blockHeaderOffset;
    info->loopStart = source->loopStart;
    info->loopEnd = source->loopEnd;
    info->dataOffset = source->dataOffset;
    info->numBlocks = source->blockCount;
    info->blockSize = source->blockSize;
    info->blockSamples = source->blockSamples;
    info->lastBlockSize = source->lastBlockSize;
    info->lastBlockSamples = source->lastBlockSamples;
    info->lastBlockPaddedSize = source->lastBlockPaddedSize;
    info->adpcmDataInterval = source->adpcmDataInterval;
    info->adpcmDataSize = source->adpcmDataSize;
    return true;
}
