/* lib/libs/nw4r_snd_snd_soundarchiveplayer_2__8020948C.c: nw4r_snd_SoundArchivePlayer_SetupSoundPlayer. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020948C size 0x12C likely: vtable 802A3340, object order */
#include "wb/libs.h"

s32 nw4r_snd_SoundArchivePlayer_CreatePlayerHeap(s32 arg0, s32 *arg1, s32 arg2, s32 arg3);
s32 nw4r_snd_SoundPlayer_ctor(void *arg0);
/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* the pointer helpers of ut/algorithm.h as the library writes them (templates; the operand order depends on it) */
namespace lib {
inline u32 GetIntPtr(const void* ptr) { return reinterpret_cast<u32>(ptr); }
template <typename T> inline void* AddOffsetToPtr(void* base, T offset) {
    return reinterpret_cast<void*>(GetIntPtr(base) + offset);
}
inline void* RoundUp(void* ptr, unsigned int alignment) {
    u32 value = reinterpret_cast<u32>(ptr);
    u32 rounded = (alignment + value - 1) & ~(alignment - 1);
    return reinterpret_cast<void*>(rounded);
}
}

/* Creates all sound players of the archive at *buffer and moves *buffer on. Each player gets its sound limit
 * and, if wanted, one heap for each sound. */
extern "C" bool nw4r_snd_SoundArchivePlayer_SetupSoundPlayer(SoundArchivePlayer* self, const SoundArchive* archive, void** buffer, void* end) {
    u32 playerCount = archive->GetPlayerCount();
    void* playerEnd = lib::RoundUp(lib::AddOffsetToPtr(*buffer, playerCount * sizeof(SoundPlayer)), 4);
    if (ut::ComparePtr(playerEnd, end) > 0) {
        return false;
    }
    void* playerBuffer = *buffer;
    *buffer = playerEnd;
    self->mSoundPlayers = static_cast<SoundPlayer*>(playerBuffer);
    self->mSoundPlayerCount = playerCount;

    u8* p = static_cast<u8*>(playerBuffer);
    /* create the players one after the other */
    for (u32 i = 0; i < playerCount; i++, p += sizeof(SoundPlayer)) {
        SoundPlayer* player = reinterpret_cast<SoundPlayer*>(p);
        if (player != NULL) {
            player = nw4r_snd_SoundPlayer_ctor(player);
        }

        SoundArchive::PlayerInfo info;
        if (!archive->ReadPlayerInfo(i, &info)) {
            continue;
        }
        player->SetPlayableSoundCount(info.playableSoundCount);
        /* this player needs no memory of its own */
        if (info.heapSize == 0) {
            continue;
        }
        for (int j = 0; j < info.playableSoundCount; j++) {
            PlayerHeap* heap = nw4r_snd_SoundArchivePlayer_CreatePlayerHeap(self, buffer, end, info.heapSize);
            if (heap == NULL) {
                return false;
            }
            player->detail_AppendPlayerHeap(heap);
        }
        player->detail_SetPlayableSoundLimit(info.playableSoundCount);
    }
    return true;
}
