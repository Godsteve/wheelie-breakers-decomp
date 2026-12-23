/* lib/libs/nw4r_snd_snd_soundsystem_2__8020C308/snd_SoundSystem.cpp: __sinit_\snd_SoundSystem_cpp. Belongs to lib/libs/nw4r_snd_snd_soundsystem_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020C308 size 0x48 proven: listed in the .ctors table at 80243414; static initialiser */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off */
#pragma cplusplus on
#include "types.h"

namespace nw4r {
namespace snd {
namespace detail {

/* Thread that carries out load tasks of the sound library in the background. */
class TaskThread { /* size 0x330 */
public:
    TaskThread();
    ~TaskThread();

    /* 0x000 */ u8 unk000[0x330];
};

}

class SoundSystem {
private:
    static detail::TaskThread sTaskThread;
};

/* The game has one task thread. This object makes the compiler write the function of this file:
 * the start-up code that calls its constructor and registers its destructor. */
detail::TaskThread SoundSystem::sTaskThread;

}
}

#pragma cplusplus reset
