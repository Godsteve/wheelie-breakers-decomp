/* lib/libs/nw4r_snd_snd_soundarchiveplayer__80208FA4.c: nw4r_snd_SoundArchivePlayer_GetRequiredMemSize. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80208FA4 size 0x138 likely: vtable 802A3340, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the size of the buffer that Setup needs for this archive. It follows the same order as SetupMram. */
extern "C" u32 nw4r_snd_SoundArchivePlayer_GetRequiredMemSize(const SoundArchivePlayer* self, const SoundArchive* archive) {
    u32 size = 0;
    u32 playerCount = archive->GetPlayerCount();
    size += ut::RoundUp(playerCount * sizeof(SoundPlayer), 4);

    for (u32 i = 0; i < playerCount; i++) {
        SoundArchive::PlayerInfo info;
        if (!archive->ReadPlayerInfo(i, &info)) {
            continue;
        }
        /* some players own a heap for each sound they can play */
        for (int j = 0; j < info.playableSoundCount; j++) {
            if (info.heapSize == 0) {
                continue;
            }
            size += sizeof(PlayerHeap);
            size = ut::RoundUp(size, 32);
            size += ut::RoundUp(info.heapSize, 4);
        }
    }

    /* table with the addresses of loaded groups */
    size += ut::RoundUp(archive->GetGroupCount() * sizeof(SoundArchivePlayer::Group) + sizeof(u32), 4);

    SoundArchive::SoundArchivePlayerInfo info;
    /* sound objects of each kind and the tracks for sequences */
    if (archive->ReadSoundArchivePlayerInfo(&info)) {
        size += ut::RoundUp(info.seqSoundCount * sizeof(SeqSound), 4);
        size += ut::RoundUp(info.strmSoundCount * sizeof(StrmSound), 4);
        size += ut::RoundUp(info.waveSoundCount * sizeof(WaveSound), 4);
        size += ut::RoundUp(info.seqTrackCount * sizeof(MmlSeqTrack), 4);
    }
    return size;
}
