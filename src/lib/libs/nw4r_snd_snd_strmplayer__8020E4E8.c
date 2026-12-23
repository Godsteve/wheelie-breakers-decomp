/* lib/libs/nw4r_snd_snd_strmplayer__8020E4E8.c: nw4r_snd_StrmPlayer_LoadStreamData. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020E4E8 size 0x260 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* The buffer as the library defines it: a function that uses a variable with an alignment attribute is optimised less
   by the compiler, so its real alignment matters here. */
static u8 sLoadBuffer[StrmPlayer::LOAD_BUFFER_SIZE] __attribute__((aligned(32)));

inline u32 GetIntPtr(const void* ptr) {
    return reinterpret_cast<u32>(ptr);
}
/* the library's AddOffsetToPtr: base address + offset */
template <typename T> inline T* AddOffset(T* ptr, u32 offset) {
    return reinterpret_cast<T*>(GetIntPtr(ptr) + offset);
}

inline bool UsesAdpcm(StrmPlayer* self) { return self->mStrmInfo.format == StrmPlayer::FORMAT_ADPCM; }
inline void SetAdpcmLoopContext(StrmPlayer* self, int channels, const u16* predScale) {
    if (UsesAdpcm(self)) {
        for (int i = 0; i < channels && i < StrmPlayer::STRM_CHANNEL_MAX; i++) {
            self->mChannels[i].adpcmPredScale = predScale[i];
        }
        self->mValidAdpcmLoop = true;
    }
}

/* Reads one block for all channels from the disc and copies it into the ring buffer of each channel. Runs in
 * the task thread. Returns false when reading fails. */
extern "C" bool nw4r_snd_StrmPlayer_LoadStreamData(StrmPlayer* self, ut::FileStream* fileStream, int offset, u32 size, u32 blockSize, int blockIndex, bool needUpdateAdpcmLoop) {
    ut::DvdFileStream* dvdStream = ut::DynamicCastDvdFileStream(fileStream);
    if (dvdStream != NULL) {
        dvdStream->SetPriority(1);
    }

    /* all streams share one load buffer */
    ut::AutoMutexLock lock(lbl_80393640);
    DCInvalidateRange(sLoadBuffer, StrmPlayer::LOAD_BUFFER_SIZE);

    u16 adpcmPredScale[StrmPlayer::STRM_CHANNEL_MAX];
    /* skip the header of the block */
    int readOffset = offset + self->mStrmInfo.blockHeaderOffset;
    int channel = 0;
    while (channel < self->mChannelCount) {
        /* read at most CHANNEL_MAX channels at once */
        int count = CHANNEL_MAX;
        if (channel + CHANNEL_MAX > self->mChannelCount) {
            count = self->mChannelCount - channel;
        }
        u32 readSize = blockSize * count;
        fileStream->Seek(readOffset, 0);
        u32 bytesRead = fileStream->Read(sLoadBuffer, readSize);
        if (bytesRead != readSize) {
            return false;
        }

        for (int i = 0; i < count; i++) {
            if (needUpdateAdpcmLoop) {
                /* first byte of ADPCM data: needed when the ring buffer starts again */
                adpcmPredScale[channel] = sLoadBuffer[blockSize * i];
            }
            const void* src = AddOffset<const void>(sLoadBuffer, blockSize * i);
            void* dst = AddOffset(self->mChannels[channel].bufferAddress, self->mDataBlockSize * blockIndex);
            /* the DSP reads main memory, so the cache is written back */
            memcpy(dst, src, blockSize);
            DCFlushRange(dst, blockSize);
            channel++;
        }
        readOffset += readSize;
    }

    if (needUpdateAdpcmLoop) {
        SetAdpcmLoopContext(self, self->mChannelCount, adpcmPredScale);
    }

    /* the stream can start when enough blocks are there */
    if (!self->mPreparedFlag) {
        self->mPrepareCounter--;
        if (self->mPrepareCounter == 0) {
            self->mPreparedFlag = true;
        }
    }
    return true;
}
