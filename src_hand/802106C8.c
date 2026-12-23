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
