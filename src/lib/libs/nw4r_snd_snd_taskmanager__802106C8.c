/* lib/libs/nw4r_snd_snd_taskmanager__802106C8.c: __dt__Q44nw4r3snd6detail4TaskFv. Belongs to lib/libs/nw4r_snd_snd_taskmanager.c, kept apart because its declarations differ from its neighbours'. */
/* 802106C8 size 0x40 exact match: base class destructor */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off */
#pragma cplusplus on
#include "types.h"

namespace nw4r {
namespace snd {
namespace detail {

/* a unit of loading work; Execute, Cancel and OnCancel are filled in by the derived classes */
class Task {
public:
    virtual ~Task();
};

/* Destructor of the base class of all load tasks. There is nothing to clean up here. */
Task::~Task() {}

}
}
}

#pragma cplusplus reset
