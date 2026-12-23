/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Constructor. The voice is not in use and owns no DSP voices. */
Voice::Voice() : mCallback(NULL), mIsActive(false), mIsStarting(false), mIsStarted(false), mIsPause(false), mSyncFlag(0) {
    for (int i = 0; i < CHANNEL_MAX; i++) {
        for (int j = 0; j < VOICES_MAX; j++) {
            mAxVoice[i][j] = NULL;
        }
    }
}
