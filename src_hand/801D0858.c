/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_bounding.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

namespace nw4hbm {
namespace lyt {

/* Type information of the class: a bounding pane is a kind of Pane. It is set up when the program starts, and the
 * compiler makes that start function. */
NW4R_UT_GET_DERIVED_RUNTIME_TYPEINFO(Bounding, Pane);

} // namespace lyt
} // namespace nw4hbm
