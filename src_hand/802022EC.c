/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the variables that all sequences share to -1, the value of a variable that was never written. */
extern "C" void InitSeqPlayer__Q44nw4r3snd6detail9SeqPlayerFv(void) {
    for (int i = 0; i < SeqPlayer::GLOBAL_VARIABLE_NUM; i++) {
        nw4r_snd_SeqPlayer_mGlobalVariable[i] = SeqPlayer::DEFAULT_VARIABLE_VALUE;
    }
}
