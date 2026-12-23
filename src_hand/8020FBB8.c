/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Does nothing: a header task that never started has nothing to clean up. */
extern "C" void nw4r_snd_StrmPlayer_StrmHeaderLoadTask_Cancel(StrmPlayer::StrmHeaderLoadTask* self) {
}
