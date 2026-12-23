/* lib/libs/nw4r_snd_snd_wavearchive__80214494.c: __ct__Q44nw4r3snd6detail17WaveArchiveReaderFPCv. Belongs to lib/libs/nw4r_snd_snd_wavearchive.c, kept apart because its declarations differ from its neighbours'. */
/* 80214494 size 0x74 guess: RWAR reader by header check */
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
/* start of a wave archive file ("RWAR") */
struct WaveArchiveHeader {
    u32 signature;        // 0x0
    u16 byteOrder;        // 0x4
    u16 version;          // 0x6
    u32 fileSize;         // 0x8
    u16 headerSize;       // 0xC
    u16 blockCount;       // 0xE
    u32 tableBlockOffset; // 0x10
    u32 tableBlockSize;   // 0x14
    u32 dataBlockOffset;  // 0x18
    u32 dataBlockSize;    // 0x1C
};
struct WaveArchiveReader {
    const void* tableBlock; // 0x0: where each wave is
    const void* dataBlock;  // 0x4: the waves themselves
};
/* Only version 1.0 of the format is known to this library. */
inline bool IsWaveArchive(const WaveArchiveHeader* header) {
    if (header->signature != 'RWAR') {
        return false;
    }
    if (header->version < NW4R_FILE_VERSION(1, 0)) {
        return false;
    }
    return header->version <= NW4R_FILE_VERSION(1, 0);
}
/* Finds the two blocks of a wave archive in memory. With a wrong file both stay NULL, and every later search
 * for a wave fails. */
extern "C" WaveArchiveReader* __ct__Q44nw4r3snd6detail17WaveArchiveReaderFPCv(WaveArchiveReader* self, const void* file) {
    const WaveArchiveHeader* header = static_cast<const WaveArchiveHeader*>(file);
    self->tableBlock = NULL;
    self->dataBlock = NULL;
    if (IsWaveArchive(header)) {
        self->dataBlock = AtOffset(header->dataBlockOffset, header);
        self->tableBlock = AtOffset(header->tableBlockOffset, header);
    }
    return self;
}
