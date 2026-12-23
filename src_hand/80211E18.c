/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Stops the voice. It keeps its hardware voices and can be started again. */
extern "C" void Stop__Q44nw4r3snd6detail5VoiceFv(Voice* self) {
    if (self->mIsStarted) {
        self->StopAllAxVoice();
        self->mIsStarted = false;
    }
    self->mIsPausing = false;
    self->mIsPause = false;
    self->mIsStarting = false;
}
