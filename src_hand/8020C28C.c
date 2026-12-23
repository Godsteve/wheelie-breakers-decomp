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
