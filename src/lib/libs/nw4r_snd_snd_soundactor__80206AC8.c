/* lib/libs/nw4r_snd_snd_soundactor__80206AC8.c: __ct__Q34nw4r3snd10SoundActorFRQ34nw4r3snd18SoundArchivePlayer. Belongs to lib/libs/nw4r_snd_snd_soundactor.c, kept apart because its declarations differ from its neighbours'. */
/* 80206AC8 size 0xC0 likely: vtable 802A3300, 4 ExternalSoundPlayers */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
extern const void* const nw4r_snd_SoundActor_vtable[];
void* nw4r_snd_ExternalSoundPlayer_ctor(void* self);
void* nw4r_snd_ExternalSoundPlayer_dtor(void* self, int inCharge);
void __construct_array(void* array, void* (*constructor)(void*), void* (*destructor)(void*, int), u32 size, u32 count);
}
static const int ACTOR_PLAYER_COUNT = 4;

/* the players follow each other every 16 bytes, so moving the actor's address on by 16 bytes moves on by one player */
struct ActorPlayerSlot {
    u8 actorHead[8];            // 0x0
    ExternalSoundPlayer player; // 0x8
};

/* Creates an actor: something in the game that makes sounds. Its first player takes any number of sounds at the same
 * time, the other three only one each, so a new sound there replaces the old one. */
extern "C" SoundActor* __ct__Q34nw4r3snd10SoundActorFRQ34nw4r3snd18SoundArchivePlayer(SoundActor* self, SoundArchivePlayer& player) {
    SetVtable(self, nw4r_snd_SoundActor_vtable);
    self->mSoundArchivePlayer = &player;
    __construct_array(self->mActorPlayers, nw4r_snd_ExternalSoundPlayer_ctor, nw4r_snd_ExternalSoundPlayer_dtor, sizeof(ExternalSoundPlayer), ACTOR_PLAYER_COUNT);

    /* volume, pitch and pan of all sounds of the actor stand behind the fields of the shared declaration */
    ActorValues* values = reinterpret_cast<ActorValues*>(self + 1);
    values->volume = 1.0f;
    values->pitch = 1.0f;
    values->pan = 0.0f;

    for (int i = 0; i < ACTOR_PLAYER_COUNT; i++) {
        ExternalSoundPlayer* player = &((ActorPlayerSlot*)((u8*)self + i * (int)sizeof(ExternalSoundPlayer)))->player;
        player->SetPlayableSoundCount(i == 0 ? 0x7FFFFFFF : 1);
    }
    return self;
}
