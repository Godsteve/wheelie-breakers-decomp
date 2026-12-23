/* lib/libs/nw4r_snd_snd_wavefile__802145B8.c: ReadWaveInfo__Q44nw4r3snd6detail14WaveFileReaderCFPQ44nw4r3snd6detail8WaveInfoPCv. Belongs to lib/libs/nw4r_snd_snd_wavefile.c, kept apart because its declarations differ from its neighbours'. */
/* 802145B8 size 0x200 likely: RWAV parsing */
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
    u8 format;                  // 0x0: a WaveFileFormat
    u8 loopFlag;                // 0x1
    u8 channelCount;            // 0x2
    u8 sampleRateHigh;          // 0x3
    u16 sampleRate;             // 0x4
    u8 dataLocationType;        // 0x6
    u32 loopStart;              // 0x8
    u32 loopEnd;                // 0xC
    u32 channelInfoTableOffset; // 0x10
    u32 dataLocation;           // 0x14
};
struct WaveChannelInfo {
    u32 channelDataOffset; // 0x0
    u32 adpcmOffset;       // 0x4: 0 if the samples are not ADPCM
};
struct WaveFileReader {
    const WaveFileInfo* waveInfo; // 0x0
};
extern "C" {
const void* GetWaveDataAddress__Q44nw4r3snd6detail14WaveFileReaderCFPCQ54nw4r3snd6detail8WaveFile15WaveChannelInfoPCv(
    const WaveFileReader* self, const WaveChannelInfo* channel, const void* waveData);
u32 nw4r_snd_AxVoice_GetSampleByDspAddress(const void* base, u32 address, AxVoice::Format format);
}
enum WaveFileFormat { FILE_FORMAT_PCM8, FILE_FORMAT_PCM16, FILE_FORMAT_ADPCM };

/* The number of a sample format in files is not the one that the voices use. */
inline AxVoice::Format GetVoiceFormat(u8 fileFormat) {
    switch (fileFormat) {
    case FILE_FORMAT_ADPCM:
        return AxVoice::FORMAT_ADPCM;
    case FILE_FORMAT_PCM16:
        return AxVoice::FORMAT_PCM16;
    case FILE_FORMAT_PCM8:
        return AxVoice::FORMAT_PCM8;
    default:
        return AxVoice::FORMAT_ADPCM;
    }
}
/* Translates the description of a wave into the form that a voice needs to play it. waveData is where the
 * samples were loaded to (NULL: they are in the wave file). */
extern "C" bool ReadWaveInfo__Q44nw4r3snd6detail14WaveFileReaderCFPQ44nw4r3snd6detail8WaveInfoPCv(const WaveFileReader* self, WaveData* wave, const void* waveData) {
    AxVoice::Format format = GetVoiceFormat(self->waveInfo->format);
    wave->sampleFormat = (SampleFormat)format;
    wave->channelCount = self->waveInfo->channelCount;
    wave->sampleRate = (self->waveInfo->sampleRateHigh << 16) + self->waveInfo->sampleRate; /* a number of 24 bits */
    wave->loopFlag = self->waveInfo->loopFlag != 0;

    /* the file counts in addresses of the sound processor; its end is the last sample, the end used here is the one behind it */
    wave->loopStart = nw4r_snd_AxVoice_GetSampleByDspAddress(NULL, self->waveInfo->loopStart, format);
    wave->loopEnd = nw4r_snd_AxVoice_GetSampleByDspAddress(NULL, self->waveInfo->loopEnd, format) + 1;

    const u32* channelOffsets = static_cast<const u32*>(AtOffset(self->waveInfo->channelInfoTableOffset, self->waveInfo));
    for (int i = 0; i < self->waveInfo->channelCount; i++) {
        if (i >= CHANNEL_MAX) {
            continue; /* a voice has only two channels, the others are not played */
        }
        ChannelParam& target = wave->channelParam[i];
        const WaveChannelInfo* channel = static_cast<const WaveChannelInfo*>(AtOffset(channelOffsets[i], self->waveInfo));
        if (channel->adpcmOffset != 0) {
            const AdpcmInfo* source = static_cast<const AdpcmInfo*>(AtOffset(channel->adpcmOffset, self->waveInfo));
            target.adpcmInfo.param = source->param;
            target.adpcmInfo.loopParam = source->loopParam;
        }
        target.dataAddr = const_cast<void*>(
            GetWaveDataAddress__Q44nw4r3snd6detail14WaveFileReaderCFPCQ54nw4r3snd6detail8WaveFile15WaveChannelInfoPCv(self, channel, waveData));
    }
    return true;
}
