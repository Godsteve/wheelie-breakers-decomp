/* lib/libs/nw4r_ut_ut_resfont__80217EB4.c: nw4r_ut_ResFont_SetResource. Belongs to lib/libs/nw4r_ut_ut_resfont.c, kept apart because its declarations differ from its neighbours'. */
/* 80217EB4 size 0x144 likely: vtable 802A3768, RFNT */
#include "wb/libs.h"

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

/* the fields of ResFontBase with the virtual functions up to GetEncoding */
class ResFont {
public:
    virtual ~ResFont();
    virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30();
    virtual void f34(); virtual void f38(); virtual void f3C(); virtual void f40(); virtual void f44();
    virtual void f48(); virtual void f4C(); virtual void f50(); virtual void f54();
    virtual int GetEncoding() const;

    bool IsManaging(const void *buffer) const { return resource == buffer; }

    /* 0x04 */ s32 readerFunc[3];
    /* 0x10 */ void *resource;
    /* 0x14 */ FontInformation *info;
};

extern "C" {
bool nw4r_ut_IsValidBinaryFile(const BinaryFileHeader *header, u32 signature, u16 version, u16 minBlocks);
FontInformation *Rebuild__Q34nw4r2ut7ResFontFPQ34nw4r2ut16BinaryFileHeader_80217FF8(BinaryFileHeader *header);
void nw4r_ut_ResFontBase_SetResourceBuffer(ResFont *self, void *buffer, FontInformation *info);
void nw4r_ut_Font_InitReaderFunc(ResFont *self, int encoding);

/* Connects the font with a font file (.brfnt) in memory. On first use the offsets in the file are changed to
 * addresses. Returns false when the object already has a font or the file is wrong. */
bool nw4r_ut_ResFont_SetResource(ResFont *self, void *file) {
    FontInformation *info = NULL;
    BinaryFileHeader *header = (BinaryFileHeader *)file;

    /* true only while no file is set */
    if (!self->IsManaging(NULL)) {
        return false;
    }
    if (header->signature == 'RFNU') { /* already prepared by Rebuild */
        BinaryBlockHeader *block = (BinaryBlockHeader *)((u8 *)header + header->headerSize);
        int i = 0;

        /* the file was used before: just look for the block with the font information */
        while (i < header->dataBlocks) {
            if (block->kind == 'FINF') {
                info = (FontInformation *)((u8 *)block + sizeof(*block));
                break;
            }
            block = (BinaryBlockHeader *)((u8 *)block + block->size);
            i++;
        }
    } else {
        /* versions 1.4 and 1.2 are accepted */
        if (header->version == 0x104) {
            if (!nw4r_ut_IsValidBinaryFile(header, 'RFNT', 0x104, 2)) {
                return false;
            }
        } else {
            if (!nw4r_ut_IsValidBinaryFile(header, 'RFNT', 0x102, 2)) {
                return false;
            }
        }
        /* change the offsets to addresses and mark the file as prepared */
        info = Rebuild__Q34nw4r2ut7ResFontFPQ34nw4r2ut16BinaryFileHeader_80217FF8(header);
    }
    if (info == NULL) {
        return false;
    }
    nw4r_ut_ResFontBase_SetResourceBuffer(self, file, info);
    nw4r_ut_Font_InitReaderFunc(self, self->GetEncoding());
    return true;
}
}

#pragma cplusplus reset
