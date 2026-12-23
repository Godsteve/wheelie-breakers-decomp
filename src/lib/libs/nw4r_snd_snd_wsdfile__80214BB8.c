/* lib/libs/nw4r_snd_snd_wsdfile__80214BB8.c: __ct__Q44nw4r3snd6detail13WsdFileReaderFPCv. Belongs to lib/libs/nw4r_snd_snd_wsdfile.c, kept apart because its declarations differ from its neighbours'. */
/* 80214BB8 size 0x90 likely: RWSD parsing */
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
/* start of a wave sound file ("RWSD") */
struct WaveSoundFileHeader {
    u32 signature;       // 0x0
    u16 byteOrder;       // 0x4
    u16 version;         // 0x6
    u32 fileSize;        // 0x8
    u16 headerSize;      // 0xC
    u16 blockCount;      // 0xE
    u32 dataBlockOffset; // 0x10
    u32 dataBlockSize;   // 0x14
    u32 waveBlockOffset; // 0x18
    u32 waveBlockSize;   // 0x1C
};
struct WsdFileReader {
    const WaveSoundFileHeader* header; // 0x0
    const void* dataBlock;             // 0x4: the sounds
    const void* waveBlock;             // 0x8: the waves they play
};
/* The library knows the versions 1.0 to 1.3 of the format. */
inline bool IsWaveSoundFile(const WaveSoundFileHeader* header) {
    if (header->signature != 'RWSD') {
        return false;
    }
    if (header->version < NW4R_FILE_VERSION(1, 0)) {
        return false;
    }
    return header->version <= NW4R_FILE_VERSION(1, 3);
}
/* Finds the blocks of a wave sound file in memory. Both blocks are optional: an offset of 0 means that the block
 * is missing. With a wrong file all pointers stay NULL. */
extern "C" WsdFileReader* __ct__Q44nw4r3snd6detail13WsdFileReaderFPCv(WsdFileReader* self, const void* file) {
    const WaveSoundFileHeader* header = static_cast<const WaveSoundFileHeader*>(file);
    self->header = NULL;
    self->dataBlock = NULL;
    self->waveBlock = NULL;
    if (IsWaveSoundFile(header)) {
        self->header = header;
        if (header->dataBlockOffset != 0) {
            self->dataBlock = AtOffset(header->dataBlockOffset, self->header);
        }
        if (self->header->waveBlockOffset != 0) {
            self->waveBlock = AtOffset(self->header->waveBlockOffset, self->header);
        }
    }
    return self;
}
