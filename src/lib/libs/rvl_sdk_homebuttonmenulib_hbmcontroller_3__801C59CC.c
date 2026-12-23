/* lib/libs/rvl_sdk_homebuttonmenulib_hbmcontroller_3__801C59CC.c: updateSound__Q210homebutton10ControllerFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmcontroller_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C59CC size 0x238 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
#include "wb/hbm_remote.h"

extern "C" {
OSTime OSGetTime(void);
u8 WPADGetRadioSensitivity(s32 chan);
}

namespace homebutton {

#define SILENCE_THAT_COUNTS_AS_REST 1000            /* milliseconds */
#define LONGEST_PLAY_TIME (8 * 60 * 1000)           /* milliseconds */
#define WEAKEST_RADIO 85

/* Runs once per frame. The speaker is silenced for a second when it has been playing for eight
   minutes without a real pause, or when the radio connection gets bad, so that the remote has its
   whole bandwidth for buttons and pointer again. */
void Controller::updateSound() {
    int channel = getChan();

    if (!remotespk->isPlaying(channel)) {
        if (mCheckSoundTimeFlag) {
            if (!mCheckSoundIntervalFlag) {
                mStopSoundTime = OSGetTime();
                mCheckSoundIntervalFlag = true;
            } else if (TICKS_TO_MILLISECONDS((u32)OSGetTime() - (u32)mStopSoundTime) >= SILENCE_THAT_COUNTS_AS_REST) {
                /* quiet long enough: the next sound starts the count from the beginning */
                mCheckSoundTimeFlag = false;
                mCheckSoundIntervalFlag = false;
            }
        }
        return;
    }

    if (mCheckSoundTimeFlag) {
        mCheckSoundIntervalFlag = false;
        if (TICKS_TO_MILLISECONDS((u32)OSGetTime() - (u32)mPlaySoundTime) >= LONGEST_PLAY_TIME) {
            mCheckSoundTimeFlag = false;
            mCheckSoundIntervalFlag = false;
            soundOff(1000);
            return;
        }
    }
    if (!mSoundOffFlag && WPADGetRadioSensitivity(channel) <= WEAKEST_RADIO) {
        soundOff(1000);
    }
}

}
