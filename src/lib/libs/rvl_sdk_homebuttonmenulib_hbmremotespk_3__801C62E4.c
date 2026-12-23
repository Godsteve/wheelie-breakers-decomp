/* lib/libs/rvl_sdk_homebuttonmenulib_hbmremotespk_3__801C62E4.c: SpeakerOnCallback__Q210homebutton9RemoteSpkFll. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmremotespk_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C62E4 size 0xE0 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
#include "wb/hbm_remote.h"

extern "C" {
void OSCancelAlarm(OSAlarm *alarm);
void OSSetAlarm(OSAlarm *alarm, OSTime tick, OSAlarmHandler handler);
void OSSetAlarmUserData(OSAlarm *alarm, void *data);
s32 WPADControlSpeaker(s32 chan, u32 command, WPADCallback callback);
}

namespace homebutton {

/* The answer to "speaker on". If all went well the next step is "play"; if the remote was busy the
   command is repeated a moment later. */
void RemoteSpk::SpeakerOnCallback(s32 chan, s32 result) {
    RemoteSpk *speaker = GetInstance();

    if (speaker == NULL) {
        return;
    }
    switch (result) {
    case WPAD_ERR_OK:
        speaker->info[chan].first = true;
        WPADControlSpeaker(chan, WPAD_SPEAKER_PLAY, SpeakerPlayCallback);
        break;
    case WPAD_ERR_NO_CONTROLLER:
        break;
    case WPAD_ERR_TRANSFER:
        speaker->info[chan].playReady = false;
        break;
    case WPAD_ERR_BUSY:
        OSSetAlarmUserData(&speaker->info[chan].alarm, (void *)chan);
        OSCancelAlarm(&speaker->info[chan].alarm);
        OSSetAlarm(&speaker->info[chan].alarm, MILLISECONDS_TO_TICKS(50), DelaySpeakerOnCallback);
        break;
    }
}

}
