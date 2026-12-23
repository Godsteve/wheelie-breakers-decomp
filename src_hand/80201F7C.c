/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* a speaker together with the alarms that stand behind the fields of the shared declaration */
struct Speaker : RemoteSpeaker {
    u8 alarms[0x6C]; // 0x3C
};
struct SpeakerManager {
    bool isInitialized;                     // 0x0
    s64 alarm[6];                           // 0x8
    Speaker speakers[WPAD_MAX_CONTROLLERS]; // 0x38
};
extern "C" {
extern SpeakerManager lbl_80377C90; /* the only manager */
extern s8 lbl_803B28A0;             /* set once the manager exists */
void __ct__Q34nw4r3snd13RemoteSpeakerFv(RemoteSpeaker* self);
}
/* Returns the manager of the four Wii Remote speakers. The first call creates it: every speaker is told
 * to which controller it belongs. */
extern "C" SpeakerManager* GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(void) {
    if (!lbl_803B28A0) {
        SpeakerManager* manager = &lbl_80377C90;
        manager->isInitialized = false;
        Speaker* speaker = manager->speakers;
        do {
            __ct__Q34nw4r3snd13RemoteSpeakerFv(speaker);
            speaker++;
        } while (speaker < manager->speakers + WPAD_MAX_CONTROLLERS);
        for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
            manager->speakers[i].mChannelIndex = i;
        }
        lbl_803B28A0 = 1;
    }
    return &lbl_80377C90;
}
