/* lib/libs/nw4r_snd_snd_wavearchive__80214508.c: GetWaveFile__Q44nw4r3snd6detail17WaveArchiveReaderCFi. Belongs to lib/libs/nw4r_snd_snd_wavearchive.c, kept apart because its declarations differ from its neighbours'. */
/* 80214508 size 0x88 guess: RWAR reader by header check */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

struct WaveFileEntry {
    Util::DataRef<void, void, void, void> file; // 0x0
    u32 size;                                   // 0x8
};
struct WaveTableBlock {
    u32 kind;                // 0x0: "TABL"
    u32 size;                // 0x4
    u32 waveCount;           // 0x8
    WaveFileEntry entries[1]; // 0xC
};
struct WaveArchiveReader {
    const WaveTableBlock* tableBlock; // 0x0
    const void* dataBlock;            // 0x4
};
/* Address of the wave file with the given number, or NULL if the archive has no such wave. */
extern "C" const void* GetWaveFile__Q44nw4r3snd6detail17WaveArchiveReaderCFi(const WaveArchiveReader* self, int index) {
    if (self->tableBlock == NULL) {
        return NULL;
    }
    if (self->dataBlock == NULL) {
        return NULL;
    }
    if (index < 0) {
        return NULL;
    }
    if (index >= self->tableBlock->waveCount) {
        return NULL;
    }
    Util::DataRef<void, void, void, void> file = self->tableBlock->entries[index].file;
    return Util::GetDataRefAddress0(file, self->dataBlock);
}
