/* lib/libs/nw4r_snd_snd_soundarchivefile__802072E0.c: Init__Q44nw4r3snd6detail22SoundArchiveFileReaderFPCv. Belongs to lib/libs/nw4r_snd_snd_soundarchivefile.c, kept apart because its declarations differ from its neighbours'. */
/* 802072E0 size 0xB0 likely: checks RSAR magic */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

struct SoundArchiveHeader {
    u32 signature;   // 0x0
    u16 byteOrder;   // 0x4
    u16 version;     // 0x6
    u32 unk8[8];     // 0x8: sizes and places of the blocks of the file
};
struct SoundArchiveHeaderWords {
    u32 words[10]; // the same header, for copying it
};
static const u32 ARCHIVE_SIGNATURE = 0x52534152; // "RSAR"

/* Checks that the data is a sound archive of a version (1.0 to 1.4) that this library can read. */
inline bool IsValidArchive(const SoundArchiveHeader* header) {
    if (header->signature != ARCHIVE_SIGNATURE) {
        return false;
    }
    if (header->version < NW4R_FILE_VERSION(1, 0)) {
        return false;
    }
    return header->version <= NW4R_FILE_VERSION(1, 4);
}
/* Keeps a copy of the header, because the caller may reuse the memory it was loaded to.
 * A file that is not valid leaves the reader unchanged. */
extern "C" void Init__Q44nw4r3snd6detail22SoundArchiveFileReaderFPCv(SoundArchiveFileReader* self, const void* data) {
    const SoundArchiveHeader* header = static_cast<const SoundArchiveHeader*>(data);
    if (!IsValidArchive(header)) {
        return;
    }
    *reinterpret_cast<SoundArchiveHeaderWords*>(self) = *static_cast<const SoundArchiveHeaderWords*>(data);
}
