/* lib/libs/nw4r_snd_snd_voice__80210F54.c: __ct__Q44nw4r3snd6detail5VoiceFv. Belongs to lib/libs/nw4r_snd_snd_voice.c, kept apart because its declarations differ from its neighbours'. */
/* 80210F54 size 0x264 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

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
