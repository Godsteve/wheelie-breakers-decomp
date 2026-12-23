/* lib/libs/rvl_sdk_homebuttonmenulib_hbmcontroller_3__801C58C0.c: playSound__Q210homebutton10ControllerFi. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmcontroller_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C58C0 size 0x9C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
#include "wb/hbm_remote.h"

extern "C" {
OSTime OSGetTime(void);
int WPADIsSpeakerEnabled(s32 chan);
}

namespace homebutton {

/* Plays a sound through the speaker of this remote and notes the time, because updateSound
   gives a speaker that has been busy for long a short rest. */
void Controller::playSound(int id) {
    if (mSoundOffFlag) {
        return;
    }
    remotespk->Play(getChan(), id, getSpeakerVol() * 10.0f);

    if (WPADIsSpeakerEnabled(getChan())) {
        if (!mCheckSoundTimeFlag) {
            mPlaySoundTime = OSGetTime();
        }
        mCheckSoundTimeFlag = true;
        mCheckSoundIntervalFlag = false;
    }
}

}
