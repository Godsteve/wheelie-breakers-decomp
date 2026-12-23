/* lib/libs/nw4r_snd_snd_remotespeakermanager_2__802020C0.c: RemoteSpeakerAlarmProc__Q44nw4r3snd6detail20RemoteSpeakerManagerFP7OSAlarmP9OSContext. Belongs to lib/libs/nw4r_snd_snd_remotespeakermanager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802020C0 size 0xF8 likely: alarm driven, 4 RemoteSpeakers */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* a speaker together with the alarms that stand behind the fields of the shared declaration */
struct Speaker : RemoteSpeaker {
    s64 continueAlarm[6]; // 0x40
    s64 intervalAlarm[6]; // 0x70
    s64 continueBeginTime; // 0xA0
};
static const int SAMPLES_PER_FRAME = 40;
struct SpeakerManager {
    bool isInitialized;                     // 0x0
    s64 alarm[6];                           // 0x8
    Speaker speakers[WPAD_MAX_CONTROLLERS]; // 0x38
};
extern "C" {
extern SpeakerManager lbl_80377C90; /* the only manager */
extern s8 lbl_803B28A0;             /* set once the manager exists */
void __ct__Q34nw4r3snd13RemoteSpeakerFv(RemoteSpeaker* self);
void UpdateStreamData__Q34nw4r3snd13RemoteSpeakerFPCs(RemoteSpeaker* self, const s16* samples);
void nw4r_snd_RemoteSpeaker_NextCommand(RemoteSpeaker* self);
s32 AXRmtGetSamplesLeft(void);
s32 AXRmtGetSamples(s32 chan, s16* samples, s32 count);
s32 AXRmtAdvancePtr(s32 count);
}
/* Returns the manager. The first call creates it: every speaker is told to which controller it belongs. */
inline SpeakerManager* GetManager() {
    if (!lbl_803B28A0) {
        lbl_80377C90.isInitialized = false;
        Speaker* speaker = lbl_80377C90.speakers;
        do {
            __ct__Q34nw4r3snd13RemoteSpeakerFv(speaker);
            speaker++;
        } while (speaker < lbl_80377C90.speakers + WPAD_MAX_CONTROLLERS);
        for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
            lbl_80377C90.speakers[i].mChannelIndex = i;
        }
        lbl_803B28A0 = 1;
    }
    return &lbl_80377C90;
}
/* Called by an alarm again and again. Once the audio hardware has produced enough samples for the Wii Remotes, they
 * are handed on to the speakers that play, and every speaker gets the chance to begin its next command. */
extern "C" void RemoteSpeakerAlarmProc__Q44nw4r3snd6detail20RemoteSpeakerManagerFP7OSAlarmP9OSContext(void* alarm, void* context) {
    SpeakerManager* manager = GetManager();
    s16 samples[SAMPLES_PER_FRAME];
    if (AXRmtGetSamplesLeft() < SAMPLES_PER_FRAME) {
        return;
    }
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        if (manager->speakers[i].mState == RemoteSpeaker::STATE_SPEAKER_PLAY) {
            AXRmtGetSamples(i, samples, SAMPLES_PER_FRAME);
            UpdateStreamData__Q34nw4r3snd13RemoteSpeakerFPCs(&manager->speakers[i], samples);
        }
        nw4r_snd_RemoteSpeaker_NextCommand(&manager->speakers[i]);
    }
    AXRmtAdvancePtr(SAMPLES_PER_FRAME);
}
