/* lib/libs/nw4r_snd_snd_wsdfile__80214D68.c: ReadWaveSoundNoteInfo__Q44nw4r3snd6detail13WsdFileReaderCFPQ44nw4r3snd6detail17WaveSoundNoteInfoii. Belongs to lib/libs/nw4r_snd_snd_wsdfile.c, kept apart because its declarations differ from its neighbours'. */
/* 80214D68 size 0x118 likely: RWSD parsing */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

struct WaveSoundHeader {
    u32 signature; // 0x0
    u16 byteOrder; // 0x4
    u16 version;   // 0x6
};
/* a note as it stands in the file */
struct WaveSoundFileNote {
    s32 waveIndex;  // 0x0
    u8 attack;      // 0x4
    u8 decay;       // 0x5
    u8 sustain;     // 0x6
    u8 release;     // 0x7
    u8 hold;        // 0x8
    u8 unk9[3];     // 0x9
    u8 originalKey; // 0xC
    u8 volume;      // 0xD
    u8 pan;         // 0xE
    u8 surroundPan; // 0xF
    f32 pitch;      // 0x10
};
typedef Util::DataRef<WaveSoundFileNote, void, void, void> NoteRef;
typedef Util::Table<NoteRef> NoteTable;
struct WaveSoundEntry {
    Util::DataRef<void, void, void, void> info;       // 0x0
    Util::DataRef<void, void, void, void> trackTable; // 0x8
    Util::DataRef<NoteTable, void, void, void> notes; // 0x10
};
struct WaveSoundDataBlock {
    u32 kind;                                              // 0x0: "DATA"
    u32 size;                                              // 0x4
    u32 soundCount;                                        // 0x8: offsets in the block count from here
    Util::DataRef<WaveSoundEntry, void, void, void> sounds[1]; // 0xC
};
struct WsdFileReader {
    const WaveSoundHeader* header;       // 0x0
    const WaveSoundDataBlock* dataBlock; // 0x4
};
/* Reads one note of a wave sound: which wave it plays, its envelope, key and volume. Files older than version 1.1
 * have no pan and pitch for a note; they get the middle and the normal pitch. */
extern "C" bool ReadWaveSoundNoteInfo__Q44nw4r3snd6detail13WsdFileReaderCFPQ44nw4r3snd6detail17WaveSoundNoteInfoii(
    const WsdFileReader* self, WaveSoundNoteInfo* info, int index, int noteIndex) {
    const WaveSoundEntry* sound = Util::GetDataRefAddress0(self->dataBlock->sounds[index], &self->dataBlock->soundCount);
    const NoteTable* notes = Util::GetDataRefAddress0(sound->notes, &self->dataBlock->soundCount);
    const WaveSoundFileNote* source = Util::GetDataRefAddress0(notes->items[noteIndex], &self->dataBlock->soundCount);

    info->waveIndex = source->waveIndex;
    info->attack = source->attack;
    info->hold = source->hold;
    info->decay = source->decay;
    info->sustain = source->sustain;
    info->release = source->release;
    info->originalKey = source->originalKey;
    info->volume = source->volume;

    if (self->header->version >= NW4R_FILE_VERSION(1, 1)) {
        info->pan = source->pan;
        info->surroundPan = source->surroundPan;
        info->pitch = source->pitch;
    } else {
        info->pan = 64;
        info->surroundPan = 0;
        info->pitch = 1.0f;
    }
    return true;
}
