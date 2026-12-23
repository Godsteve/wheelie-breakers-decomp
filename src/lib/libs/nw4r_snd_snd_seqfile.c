/* lib/libs/nw4r_snd_snd_seqfile.c  0x80202234-0x802022EC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80202234 size 0xB8 likely: RSEQ file parsing */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
u32 strlen(const char* text);
int strncmp(const char* a, const char* b, u32 count);
}
/* a named place in the sequence data */
struct SeqLabel {
    u32 kind;       // 0x0
    u32 size;       // 0x4
    u32 dataOffset; // 0x8
    u32 nameLength; // 0xC
    char name[1];   // 0x10: without a zero at the end
};
struct SeqLabelBlock {
    u32 kind;       // 0x0: "LABL"
    u32 size;       // 0x4
    u32 labelCount; // 0x8
    u32 offsets[1]; // 0xC: they count from labelCount on
};
struct SeqFileHeader {
    u8 common[0x18];      // 0x0
    u32 labelBlockOffset; // 0x18
};
/* Finds the place in the sequence data that has the given name and stores it in offset. Returns false if the file
 * has no such label.
 * Not finished: 7 of the 46 instructions differ, the size is right. */
extern "C" bool ReadOffsetByLabel__Q44nw4r3snd6detail13SeqFileReaderCFPCcPUl(const SeqFileReader* self, const char* label, u32* offset) {
    const SeqFileHeader* header = static_cast<const SeqFileHeader*>(self->mHeader);
    const SeqLabelBlock* block = (const SeqLabelBlock*)(header->labelBlockOffset + (u32)header);
    /* No block with labels. */
    if (block == NULL) {
        return false;
    }
    u32 count;
    u32 length;
    length = strlen(label);
    count = block->labelCount;
    /* Compare the length first, because the names in the file have no zero at the end. */
    for (u32 i = 0; i < count; i++) {
        const SeqLabel* entry = static_cast<const SeqLabel*>(ut::AddOffsetToPtr(block, block->offsets[i]));
        if (length == entry->nameLength && strncmp(label, entry->name, length) == 0) {
            *offset = entry->dataOffset;
            return true;
        }
    }
    return false;
}
#endif
