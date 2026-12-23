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
