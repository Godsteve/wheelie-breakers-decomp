/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
#include "wb/hbm_remote.h"

extern "C" {
void OSCreateAlarm(OSAlarm *alarm);
void OSSetPeriodicAlarm(OSAlarm *alarm, OSTime start, OSTime period, OSAlarmHandler handler);
OSTime OSGetTime(void);
}

namespace homebutton {

/* time that the 40 samples of one packet last, in nanoseconds (6000 samples a second) */
#define PACKET_TIME 6666667

/* Starts sending sound to the remotes and sets all of them to "silent". */
void RemoteSpk::Start() {
    if (!available) {
        return;
    }
    OSCreateAlarm(&speakerAlarm);
    OSSetPeriodicAlarm(&speakerAlarm, OSGetTime(), NANOSECONDS_TO_TICKS(PACKET_TIME), UpdateSpeaker);

    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        OSCreateAlarm(&info[i].alarm);
        info[i].in_pcm = NULL;
        info[i].seId = -1;
        info[i].first = true;
        info[i].playReady = true;
    }
}

}
