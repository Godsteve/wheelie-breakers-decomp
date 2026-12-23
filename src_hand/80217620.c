/* wb-flags: -inline auto -ipa file -fp_contract off */
#pragma cplusplus on
#include "types.h"

extern "C" void OSInitMutex(void *mutex);

namespace nw4r {
namespace ut {
namespace {

class Mutex { /* OSMutex, size 0x18 */
public:
    Mutex() { OSInitMutex(this); }

    /* 0x00 */ u32 unk00[6];
};

struct LCImpl { /* size 0x1C; state of the locked cache */
    LCImpl() : isEnabled(false) {}

    /* 0x00 */ bool isEnabled;
    /* 0x04 */ Mutex mutex;
};

LCImpl sLCImpl;

}

/* stands for the functions of the file that use the object */
const bool &LC_IsEnabled() { return sLCImpl.isEnabled; }

}
}

#pragma cplusplus reset
