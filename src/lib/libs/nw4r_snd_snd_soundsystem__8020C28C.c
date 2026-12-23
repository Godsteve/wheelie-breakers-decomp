/* lib/libs/nw4r_snd_snd_soundsystem__8020C28C.c: IsInitializedSoundSystem__Q34nw4r3snd11SoundSystemFv. Belongs to lib/libs/nw4r_snd_snd_soundsystem.c, kept apart because its declarations differ from its neighbours'. */
/* 8020C28C size 0x8 likely: OSRegisterVersion of NW4R snd, sets all managers up */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" bool lbl_803B28B8; /* sInitialized, private to the file of the sound system */
#define sInitialized lbl_803B28B8
/* Tells whether InitSoundSystem has already run. */
bool SoundSystem::IsInitializedSoundSystem() { return sInitialized; }
