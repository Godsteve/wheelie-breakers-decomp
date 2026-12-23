/* lib/libs/nw4r_snd_snd_basicsound_2__801FC8EC.c: nw4r_snd_BasicSound_SetOutputLineFlag. Belongs to lib/libs/nw4r_snd_snd_basicsound_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC8EC size 0x8 guess: writes +0xB8 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Chooses the outputs of the sound (TV and Wii Remote speakers) as bit flags. */
extern "C" void nw4r_snd_BasicSound_SetOutputLineFlag(BasicSound* self, int flags) {
    self->mOutputLineFlag = flags;
}
