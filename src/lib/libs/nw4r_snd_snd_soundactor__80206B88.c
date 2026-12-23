/* lib/libs/nw4r_snd_snd_soundactor__80206B88.c: __dt__Q34nw4r3snd10SoundActorFv. Belongs to lib/libs/nw4r_snd_snd_soundactor.c, kept apart because its declarations differ from its neighbours'. */
/* 80206B88 size 0xA8 likely: vtable 802A3300, 4 ExternalSoundPlayers */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
extern const void* const nw4r_snd_SoundActor_vtable[];
void nw4r_snd_ExternalSoundPlayer_detachSoundActorAll(ExternalSoundPlayer* self, SoundActor* actor);
void* nw4r_snd_ExternalSoundPlayer_dtor(void* self, int inCharge);
void __destroy_arr(void* array, void* (*destructor)(void*, int), u32 size, u32 count);
void __dl__FPv(void* object);
}
static const int ACTOR_PLAYER_COUNT = 4;

/* The sounds of an actor may go on after the actor is gone, so they must forget it first.
 * inCharge > 0 means that the memory of the object is freed too. */
extern "C" SoundActor* __dt__Q34nw4r3snd10SoundActorFv(SoundActor* self, int inCharge) {
    if (self != NULL) {
        SetVtable(self, nw4r_snd_SoundActor_vtable);
        for (int i = 0; i < ACTOR_PLAYER_COUNT; i++) {
            nw4r_snd_ExternalSoundPlayer_detachSoundActorAll(&self->mActorPlayers[i], self);
        }
        __destroy_arr(self->mActorPlayers, nw4r_snd_ExternalSoundPlayer_dtor, sizeof(ExternalSoundPlayer), ACTOR_PLAYER_COUNT);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
