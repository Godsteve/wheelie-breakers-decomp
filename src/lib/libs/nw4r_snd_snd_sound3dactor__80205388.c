/* lib/libs/nw4r_snd_snd_sound3dactor__80205388.c: __ct__Q34nw4r3snd12Sound3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager. Belongs to lib/libs/nw4r_snd_snd_sound3dactor.c, kept apart because its declarations differ from its neighbours'. */
/* 80205388 size 0x90 likely: vtable 802A3278, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
extern const void* const nw4r_snd_Sound3DActor_vtable[];
SoundActor* __ct__Q34nw4r3snd10SoundActorFRQ34nw4r3snd18SoundArchivePlayer(SoundActor* self, SoundArchivePlayer& player);
}
/* Creates an actor at the origin that does not move. The reset flag stays on until the first position is set,
 * so that the jump there does not count as a movement. */
extern "C" Sound3DActor* __ct__Q34nw4r3snd12Sound3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(
    Sound3DActor* self, SoundArchivePlayer& player, Sound3DManager& manager) {
    __ct__Q34nw4r3snd10SoundActorFRQ34nw4r3snd18SoundArchivePlayer(self, player);
    self->vtable = (void*)nw4r_snd_Sound3DActor_vtable;
    self->vtable2 = (void*)(nw4r_snd_Sound3DActor_vtable + 7); /* the part for the ambient callbacks */
    /* mManager is a reference, and a reference cannot be set by an assignment: write the pointer behind it */
    *static_cast<Sound3DManager**>(ut::AddOffsetToPtr(self, 0x58)) = &manager;
    self->mSoundArchivePlayer3D = &player;
    self->mUserParam = 0;
    self->mPosition.x = 0.0f;
    self->mPosition.y = 0.0f;
    self->mPosition.z = 0.0f;
    self->mVelocity.x = 0.0f;
    self->mVelocity.y = 0.0f;
    self->mVelocity.z = 0.0f;
    self->resetPending_ = true;
    return self;
}
