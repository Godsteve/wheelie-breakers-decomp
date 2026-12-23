/* lib/libs/nw4r_snd_snd_remotespeaker__802018E4.c: UpdateStreamData__Q34nw4r3snd13RemoteSpeakerFPCs. Belongs to lib/libs/nw4r_snd_snd_remotespeaker.c, kept apart because its declarations differ from its neighbours'. */
/* 802018E4 size 0x304 likely: WPAD speaker calls, WENC encode, object order */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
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
static const int ENCODED_BYTES = SAMPLES_PER_FRAME / 2; /* two samples fit into one byte */

#define TICKS_PER_SECOND (*(u32*)0x800000F8 / 4) /* the clock runs at a quarter of the bus speed */
static const s64 CONTINUE_SECONDS = 480; /* after 8 minutes without a break the speaker needs one */

extern "C" {
void OSCancelAlarm(void* alarm);
void OSSetAlarm(void* alarm, s64 ticks, void* handler);
s64 OSGetTime(void);
BOOL WPADCanSendStreamData(s32 chan);
s32 WPADSendStreamData(s32 chan, void* data, u16 length);
s32 WENCGetEncodeData(void* info, u32 flag, const s16* samples, s32 count, u8* data);
void ContinueAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext(void* alarm, void* context);
void IntervalAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext(void* alarm, void* context);
}
/* Looks at two samples at a time. */
inline bool IsAllSampleZero(const s16* samples) {
    const u32* words = reinterpret_cast<const u32*>(samples);
    bool isAllZero = true;
    for (int i = 0; i < SAMPLES_PER_FRAME / 2; i++) {
        if (words[i] != 0) {
            isAllZero = false;
            break;
        }
    }
    return isAllZero;
}
/* Forgets everything that has to do with the current sound and ends both alarms. */
inline void ClearPlayState(Speaker* speaker) {
    speaker->mPlayFlag = false;
    speaker->mEnableFlag = false;
    OSCancelAlarm(speaker->continueAlarm);
    speaker->mContinueFlag = false;
    OSCancelAlarm(speaker->intervalAlarm);
    speaker->mIntervalFlag = false;
}
/* Sends the next samples to the speaker of a Wii Remote. Silence is not sent.
 * Whenever the sound begins or ends, the alarms that watch over the playing time are set again. */
extern "C" void UpdateStreamData__Q34nw4r3snd13RemoteSpeakerFPCs(Speaker* self, const s16* samples) {
    if (self->mState != RemoteSpeaker::STATE_SPEAKER_PLAY) {
        return;
    }
    bool isPlaying = true;
    if (self->mEnableFlag ? IsAllSampleZero(samples) : true) {
        isPlaying = false;
    }
    bool isBegin = !self->mPlayFlag && isPlaying;
    bool isEnd = self->mPlayFlag && !isPlaying;

    if (isPlaying) {
        ut::AutoInterruptLock lock;
        if (!WPADCanSendStreamData(self->mChannelIndex)) {
            return;
        }
        u8 encoded[ENCODED_BYTES];
        u32 encodeFlag = self->mFirstEncodeFlag ? 0 : 1; /* 1: go on with the state of the encoder */
        self->mFirstEncodeFlag = false;
        WENCGetEncodeData(self->mEncodeInfo, encodeFlag, samples, SAMPLES_PER_FRAME, encoded);
        s32 result = WPADSendStreamData(self->mChannelIndex, encoded, ENCODED_BYTES);
        if (result != 0) {
            /* sending failed: begin again with switching the speaker on */
            self->mState = RemoteSpeaker::STATE_INVALID;
            self->mInternalCommand = RemoteSpeaker::COMMAND_SPEAKER_ON;
            ClearPlayState(self);
            self->mContinueFlag = false;
            self->mPlayFlag = false;
            self->mEnableFlag = true;
            self->mIntervalFlag = false;
            return;
        }
    }

    if (isBegin) {
        ut::AutoInterruptLock lock;
        if (!self->mContinueFlag) {
            OSSetAlarm(self->continueAlarm, CONTINUE_SECONDS * TICKS_PER_SECOND, ContinueAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext);
            self->continueBeginTime = OSGetTime();
            self->mContinueFlag = true;
        }
        OSCancelAlarm(self->intervalAlarm);
        self->mIntervalFlag = false;
    }
    if (isEnd) {
        ut::AutoInterruptLock lock;
        self->mIntervalFlag = true;
        OSCancelAlarm(self->intervalAlarm);
        OSSetAlarm(self->intervalAlarm, TICKS_PER_SECOND, IntervalAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext);
    }
    self->mPlayFlag = isPlaying;
}
