/* lib/libs/nw4r_snd_snd_soundsystem__8020C08C.c: nw4r_snd_SoundSystem_InitSoundSystem_priority. Belongs to lib/libs/nw4r_snd_snd_soundsystem.c, kept apart because its declarations differ from its neighbours'. */
/* 8020C08C size 0x48 likely: builds the default param and calls InitSoundSystem */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" u8 lbl_80378900[SoundSystem::WORK_SIZE]; /* work memory of the sound system */
extern "C" void nw4r_snd_SoundSystem_InitSoundSystem_priority(s32 soundThreadPriority, s32 dvdThreadPriority) {
    SoundSystem::SoundSystemParam param;
    param.soundThreadPriority = soundThreadPriority;
    param.soundThreadStackSize = SoundSystem::DEFAULT_SOUND_THREAD_STACK_SIZE;
    param.dvdThreadPriority = dvdThreadPriority;
    param.dvdThreadStackSize = SoundSystem::DEFAULT_DVD_THREAD_STACK_SIZE;
    SoundSystem::InitSoundSystem(param, lbl_80378900, sizeof(lbl_80378900));
}
