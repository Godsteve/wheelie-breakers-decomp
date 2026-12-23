/* lib/libs/rvl_sdk_homebuttonmenulib_hbmremotespk_4__801C63F4.c: SpeakerPlayCallback__Q210homebutton9RemoteSpkFll. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmremotespk_4.c, kept apart because its declarations differ from its neighbours'. */
/* 801C63F4 size 0xE4 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
#include "wb/hbm_remote.h"

extern "C" {
void OSCancelAlarm(OSAlarm *alarm);
void OSSetAlarm(OSAlarm *alarm, OSTime tick, OSAlarmHandler handler);
void OSSetAlarmUserData(OSAlarm *alarm, void *data);
}

namespace homebutton {

/* The answer to "play", the last step of switching a speaker on: from now on it takes sounds, or
   does not. If the remote was busy the command is repeated a moment later. */
void RemoteSpk::SpeakerPlayCallback(s32 chan, s32 result) {
    RemoteSpk *speaker = GetInstance();

    if (speaker == NULL) {
        return;
    }
    switch (result) {
    case WPAD_ERR_OK:
        speaker->info[chan].playReady = true;
        break;
    case WPAD_ERR_TRANSFER:
        speaker->info[chan].playReady = false;
        break;
    case WPAD_ERR_NO_CONTROLLER:
        speaker->info[chan].playReady = false;
        break;
    case WPAD_ERR_BUSY:
        OSSetAlarmUserData(&speaker->info[chan].alarm, (void *)chan);
        OSCancelAlarm(&speaker->info[chan].alarm);
        OSSetAlarm(&speaker->info[chan].alarm, MILLISECONDS_TO_TICKS(50), DelaySpeakerPlayCallback);
        break;
    }
}

}
