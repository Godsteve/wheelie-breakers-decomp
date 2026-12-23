/* lib/libs/nw4r_snd_snd_strmfile__8020CC78.c: ReadStrmTrackInfo__Q44nw4r3snd6detail14StrmFileReaderCFPQ54nw4r3snd6detail14StrmFileReader13StrmTrackInfoi. Belongs to lib/libs/nw4r_snd_snd_strmfile.c, kept apart because its declarations differ from its neighbours'. */
/* 8020CC78 size 0x2C4 guess: RSTM file parsing */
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

struct SimpleTrackInfo {
    u8 channelCount;    // 0x0
    u8 channelIndex[1]; // 0x1
};
struct ExtendedTrackInfo {
    u8 volume;          // 0x0
    u8 pan;             // 0x1
    u8 unk2[6];         // 0x2
    u8 channelCount;    // 0x8
    u8 channelIndex[1]; // 0x9
};
enum { TRACK_DATA_SIMPLE, TRACK_DATA_EXTENDED };

inline const HeadReferences* GetReferences(const StrmFileReader* reader) { return &static_cast<const HeadBlock*>(reader->mHeadBlock)->references; }

/* Reads which channels of the stream belong to a track, and how loud and where it plays. The simple form of the data
 * has no volume and pan: such a track gets full volume in the middle. Returns false if the track does not exist. */
extern "C" bool ReadStrmTrackInfo__Q44nw4r3snd6detail14StrmFileReaderCFPQ54nw4r3snd6detail14StrmFileReader13StrmTrackInfoi(
    const StrmFileReader* self, StrmFileReader::StrmTrackInfo* info, int trackIndex) {
    const TrackTable* table = Util::GetDataRefAddress0(GetReferences(self)->trackTable, GetReferences(self));
    if (trackIndex >= table->trackCount) {
        return false;
    }
    switch (table->trackDataType) {
    case TRACK_DATA_SIMPLE: {
        const SimpleTrackInfo* source = static_cast<const SimpleTrackInfo*>(Util::GetDataRefAddress0(table->refs[trackIndex], GetReferences(self)));
        if (source == NULL) {
            return false;
        }
        info->volume = 127;
        info->pan = 64;
        info->channelCount = source->channelCount;
        int count = ut::Min(info->channelCount, (int)StrmFileReader::TRACK_CHANNEL_MAX);
        for (int i = 0; i < count; i++) {
            info->channelIndex[i] = source->channelIndex[i];
        }
        break;
    }
    case TRACK_DATA_EXTENDED: {
        const ExtendedTrackInfo* source = static_cast<const ExtendedTrackInfo*>(Util::GetDataRefAddress0(table->refs[trackIndex], GetReferences(self)));
        if (source == NULL) {
            return false;
        }
        info->volume = source->volume;
        info->pan = source->pan;
        info->channelCount = source->channelCount;
        int count = ut::Min(info->channelCount, (int)StrmFileReader::TRACK_CHANNEL_MAX);
        for (int i = 0; i < count; i++) {
            info->channelIndex[i] = source->channelIndex[i];
        }
        break;
    }
    }
    return true;
}
