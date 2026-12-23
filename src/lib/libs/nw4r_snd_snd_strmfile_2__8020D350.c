/* lib/libs/nw4r_snd_snd_strmfile_2__8020D350.c: ReadAdpcBlockData__Q44nw4r3snd6detail14StrmFileLoaderFPUsPUsii. Belongs to lib/libs/nw4r_snd_snd_strmfile_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020D350 size 0x1B4 likely: reads start ADPC block */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

struct StreamFileHeader {
    u8 common[0x18];      // 0x0
    u32 adpcmBlockOffset; // 0x18
};
/* the last two samples of a channel before a block; the decoder needs them to start there */
struct SampleHistory {
    u16 yn1;
    u16 yn2;
};
inline bool IsFileLoaded(const StrmFileLoader* loader) { return loader->mReader.mHeader != NULL; }
inline u32 GetAdpcmBlockOffset(const StrmFileLoader* loader) {
    if (IsFileLoaded(loader)) {
        return static_cast<const StreamFileHeader*>(loader->mReader.mHeader)->adpcmBlockOffset;
    }
    return 0;
}
/* Reads the decoder state for the start of a block, so that the stream can begin to play there.
 * The file is read directly from the disc: this needs an aligned buffer and a multiple of 32 bytes. */
extern "C" bool ReadAdpcBlockData__Q44nw4r3snd6detail14StrmFileLoaderFPUsPUsii(StrmFileLoader* self, u16* yn1, u16* yn2, int block, int channels) {
    static const int BLOCK_HEADER_SIZE = 8;

    if (!IsFileLoaded(self)) {
        return false;
    }
    u16 buffer[16] __attribute__((aligned(32)));
    self->mStream.Seek(GetAdpcmBlockOffset(self) + block * channels * sizeof(SampleHistory) + BLOCK_HEADER_SIZE, 0);
    if (self->mStream.Read(buffer, sizeof(buffer)) != sizeof(buffer)) {
        return false;
    }
    for (int i = 0; i < channels; i++) {
        yn1[i] = buffer[i * 2];
        yn2[i] = buffer[i * 2 + 1];
    }
    return true;
}
