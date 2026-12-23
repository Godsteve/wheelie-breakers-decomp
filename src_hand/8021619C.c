#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

struct BinaryFileHeader { /* size 0x10 */
    /* 0x0 */ u32 signature;
    /* 0x4 */ u16 byteOrder;
    /* 0x6 */ u16 version;
    /* 0x8 */ u32 fileSize;
    /* 0xC */ u16 headerSize;
    /* 0xE */ u16 dataBlocks;
};
struct BinaryBlockHeader { /* size 8 */
    /* 0x0 */ u32 kind;
    /* 0x4 */ u32 size;
};
enum { FILE_IS_BIG_ENDIAN = 0xFEFF };

/* Checks the header of a library file: kind, byte order, version, size and number of blocks. signature is the
 * expected kind as four letters. */
extern "C" bool nw4r_ut_IsValidBinaryFile(const BinaryFileHeader *header, u32 signature, u16 version, u16 minBlocks) {
    if (header->signature != signature) {
        return false;
    }
    if (header->byteOrder != FILE_IS_BIG_ENDIAN) {
        return false;
    }
    if (header->version != version) {
        return false;
    }
    /* large enough for its header and at least minBlocks block headers? */
    if (header->fileSize < sizeof(BinaryFileHeader) + sizeof(BinaryBlockHeader) * minBlocks) {
        return false;
    }
    if (header->dataBlocks < minBlocks) {
        return false;
    }
    return true;
}

#pragma cplusplus reset
