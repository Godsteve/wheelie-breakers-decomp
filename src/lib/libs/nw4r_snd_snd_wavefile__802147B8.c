/* lib/libs/nw4r_snd_snd_wavefile__802147B8.c: GetWaveDataAddress__Q44nw4r3snd6detail14WaveFileReaderCFPCQ54nw4r3snd6detail8WaveFile15WaveChannelInfoPCv. Belongs to lib/libs/nw4r_snd_snd_wavefile.c, kept apart because its declarations differ from its neighbours'. */
/* 802147B8 size 0x68 likely: RWAV parsing */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* All positions in the file count from the start of the block or structure given as base. */
inline const void* AtOffset(u32 offset, const void* base) {
    return (const void*)(offset + (u32)base);
}
/* how the file describes a wave */
struct WaveFileInfo {
    u8 format;                  // 0x0
    u8 loopFlag;                // 0x1
    u8 channelCount;            // 0x2
    u8 sampleRateHigh;          // 0x3
    u16 sampleRate;             // 0x4
    u8 dataLocationType;        // 0x6: a REFTYPE value
    u32 loopStart;              // 0x8
    u32 loopEnd;                // 0xC
    u32 channelInfoTableOffset; // 0x10
    u32 dataLocation;           // 0x14: an address or an offset
};
struct WaveChannelInfo {
    u32 channelDataOffset; // 0x0
    u32 adpcmOffset;       // 0x4
};
struct WaveFileReader {
    const WaveFileInfo* waveInfo; // 0x0
};
/* Address of the samples of one channel. waveData is where the sample data was loaded to; NULL means that the
 * samples follow in the wave file itself, so the offset counts from the description of the wave. */
extern "C" const void* GetWaveDataAddress__Q44nw4r3snd6detail14WaveFileReaderCFPCQ54nw4r3snd6detail8WaveFile15WaveChannelInfoPCv(
    const WaveFileReader* self, const WaveChannelInfo* channel, const void* waveData) {
    bool isInWaveFile = waveData == NULL;
    if (waveData == NULL) {
        waveData = self->waveInfo;
    }
    const WaveFileInfo* info = self->waveInfo;
    const void* samples;
    switch (info->dataLocationType) {
    case 0: /* offset */
        samples = AtOffset(info->dataLocation, waveData);
        if (isInWaveFile) {
            samples = AtOffset(8, samples); /* name and size of the data block */
        }
        break;
    case 1: /* address */
        samples = (const void*)info->dataLocation;
        break;
    default:
        return NULL;
    }
    return AtOffset(channel->channelDataOffset, samples);
}
