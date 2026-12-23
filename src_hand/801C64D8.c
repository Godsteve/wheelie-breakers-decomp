/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
#include "wb/hbm_remote.h"

extern "C" {
s32 WPADControlSpeaker(s32 chan, u32 command, WPADCallback callback);
}

namespace homebutton {

/* Switches the speaker of a remote on. This takes several commands; SpeakerOnCallback goes on when
   the first one is through, and playReady stays false until the last one is. */
void RemoteSpk::Connect(s32 chan) {
    if (!available) {
        return;
    }
    WPADControlSpeaker(chan, WPAD_SPEAKER_ON, SpeakerOnCallback);
    for (int i = 0; i < 8; i++) {
        info[chan].wencinfo.state[i] = 0;
    }
    info[chan].first = true;
    info[chan].playReady = false;
}

}
