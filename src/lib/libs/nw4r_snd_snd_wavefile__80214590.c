/* lib/libs/nw4r_snd_snd_wavefile__80214590.c: __ct__Q44nw4r3snd6detail14WaveFileReaderFPCQ54nw4r3snd6detail8WaveFile10FileHeader. Belongs to lib/libs/nw4r_snd_snd_wavefile.c, kept apart because its declarations differ from its neighbours'. */
/* 80214590 size 0x20 likely: RWAV parsing */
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
struct WaveFileHeader {
    u8 common[0x10];     // 0x0: signature, version and size of the file
    u32 infoBlockOffset; // 0x10
};
struct WaveFileReader {
    const void* waveInfo; // 0x0
};
/* Finds the description of the wave. It stands in the information block of the file, behind the 8 bytes with the
 * name and the size of the block. Without such a block the reader stays empty. */
extern "C" WaveFileReader* __ct__Q44nw4r3snd6detail14WaveFileReaderFPCQ54nw4r3snd6detail8WaveFile10FileHeader(WaveFileReader* self, const WaveFileHeader* header) {
    self->waveInfo = NULL;
    const void* infoBlock = AtOffset(header->infoBlockOffset, header);
    if (infoBlock != NULL) {
        self->waveInfo = AtOffset(8, infoBlock);
    }
    return self;
}
