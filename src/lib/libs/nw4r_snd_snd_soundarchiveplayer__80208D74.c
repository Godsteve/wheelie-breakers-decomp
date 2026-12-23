/* lib/libs/nw4r_snd_snd_soundarchiveplayer__80208D74.c: nw4r_snd_SoundArchivePlayer_Setup. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80208D74 size 0x104 likely: SoundSystem check, SetupMram, SetupStrmBuffer */
#include "wb/libs.h"

s32 nw4r_snd_SoundArchivePlayer_SetupMram(void *arg0, s32 arg1, u32 *arg2, s32 arg3, s32 arg_sp0);
/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

inline int GetStrmChannelCount(const SoundArchive* archive) {
    int channels = 0;
    SoundArchive::SoundArchivePlayerInfo info;
    if (archive->ReadSoundArchivePlayerInfo(&info)) {
        channels = info.strmChannelCount;
    }
    return channels;
}
inline u32 GetRequiredStrmBufferSize(const SoundArchive* archive) {
    static const u32 STRM_BUFFER_SIZE = 0xA000; /* bytes for one channel */
    return GetStrmChannelCount(archive) * STRM_BUFFER_SIZE;
}
inline bool SetupStrmBuffer(SoundArchivePlayer* self, const SoundArchive* archive, void* buffer, u32 size) {
    if (size < GetRequiredStrmBufferSize(archive)) {
        return false;
    }
    int channels = 0;
    SoundArchive::SoundArchivePlayerInfo info;
    if (archive->ReadSoundArchivePlayerInfo(&info)) {
        channels = info.strmChannelCount;
    }
    self->mStrmBufferPool.Setup(buffer, size, channels);
    return true;
}
/* Connects the player with a sound archive. buffer gets all sound objects, strmBuffer the data of the streams
 * (0xA000 bytes for each channel). Fails when the sound system is not ready or a buffer is too small. */
extern "C" bool nw4r_snd_SoundArchivePlayer_Setup(SoundArchivePlayer* self, const SoundArchive* archive, void* buffer, u32 size, void* strmBuffer,
                                                  u32 strmBufferSize) {
    if (!SoundSystem::IsInitializedSoundSystem()) {
        return false;
    }
    if (!nw4r_snd_SoundArchivePlayer_SetupMram(self, archive, buffer, size)) {
        return false;
    }
    /* divide the stream buffer into channels */
    if (!SetupStrmBuffer(self, archive, strmBuffer, strmBufferSize)) {
        return false;
    }
    self->mSeqTrackAllocator = &self->mMmlSeqTrackAllocator;
    return true;
}
