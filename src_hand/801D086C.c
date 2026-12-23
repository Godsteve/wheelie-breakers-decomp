#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" {
int strncmp(const char *a, const char *b, unsigned long size);
}

namespace nw4r {
namespace lyt {
namespace detail {
/* Returns whether two pane names are equal. A name has at most 16 characters. */
bool EqualsPaneName(const char *name1, const char *name2) {
    return strncmp(name1, name2, 16) == 0;
}
} // namespace detail
} // namespace lyt
} // namespace nw4r

#pragma cplusplus reset
