/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" bool ReadSoundArchivePlayerInfo__Q34nw4r3snd12SoundArchiveCFPQ44nw4r3snd12SoundArchive22SoundArchivePlayerInfo(
    const SoundArchive* self, SoundArchive::SoundArchivePlayerInfo* info);

/* Bytes of work memory the 3D sound manager needs: one parameter block for every sound of the archive
 * that can play at the same time. */
extern "C" u32 GetRequiredMemSize__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchive(Sound3DManager* self, const SoundArchive* archive) {
    int soundCount = 0;
    SoundArchive::SoundArchivePlayerInfo info;
    if (ReadSoundArchivePlayerInfo__Q34nw4r3snd12SoundArchiveCFPQ44nw4r3snd12SoundArchive22SoundArchivePlayerInfo(archive, &info)) {
        soundCount += info.seqSoundCount;
        soundCount += info.strmSoundCount;
        soundCount += info.waveSoundCount;
    }
    return soundCount * sizeof(Sound3DParam);
}
