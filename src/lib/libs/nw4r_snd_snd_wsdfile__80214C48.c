/* lib/libs/nw4r_snd_snd_wsdfile__80214C48.c: ReadWaveSoundInfo__Q44nw4r3snd6detail13WsdFileReaderCFPQ44nw4r3snd6detail13WaveSoundInfoi. Belongs to lib/libs/nw4r_snd_snd_wsdfile.c, kept apart because its declarations differ from its neighbours'. */
/* 80214C48 size 0x120 likely: RWSD parsing */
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
/* the settings of a sound as they stand in the file */
struct WaveSoundFileInfo {
    f32 pitch;      // 0x0
    u8 pan;         // 0x4
    u8 surroundPan; // 0x5
    u8 fxSendA;     // 0x6
    u8 fxSendB;     // 0x7
    u8 fxSendC;     // 0x8
    u8 mainSend;    // 0x9
};
struct WaveSoundEntry {
    Util::DataRef<WaveSoundFileInfo, void, void, void> info; // 0x0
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
/* Reads the settings of one wave sound. Older files do not contain all of them; what is missing gets the
 * neutral value: normal pitch, middle, no effects, full volume on the main output. */
extern "C" bool ReadWaveSoundInfo__Q44nw4r3snd6detail13WsdFileReaderCFPQ44nw4r3snd6detail13WaveSoundInfoi(const WsdFileReader* self, WaveSoundInfo* info, int index) {
    const WaveSoundEntry* sound = Util::GetDataRefAddress0(self->dataBlock->sounds[index], &self->dataBlock->soundCount);
    const WaveSoundFileInfo* source = Util::GetDataRefAddress0(sound->info, &self->dataBlock->soundCount);

    if (self->header->version >= NW4R_FILE_VERSION(1, 2)) {
        info->pitch = source->pitch;
        info->pan = source->pan;
        info->surroundPan = source->surroundPan;
        info->fxSendA = source->fxSendA;
        info->fxSendB = source->fxSendB;
        info->fxSendC = source->fxSendC;
        info->mainSend = source->mainSend;
    } else if (self->header->version >= NW4R_FILE_VERSION(1, 1)) {
        info->pitch = source->pitch;
        info->pan = source->pan;
        info->surroundPan = source->surroundPan;
        info->fxSendA = 0;
        info->fxSendB = 0;
        info->fxSendC = 0;
        info->mainSend = 127;
    } else {
        info->pitch = 1.0f;
        info->pan = 64;
        info->surroundPan = 0;
        info->fxSendA = 0;
        info->fxSendB = 0;
        info->fxSendC = 0;
        info->mainSend = 127;
    }
    return true;
}
