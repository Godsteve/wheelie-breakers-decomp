/* lib/libs/nw4r_snd_snd_voice_2__802115B8.c: nw4r_snd_Voice_Update. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802115B8 size 0x2C0 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sends changed values to the DSP and starts, pauses or continues the DSP voices. */
extern "C" void nw4r_snd_Voice_Update(Voice* self) {
    enum { STATE_NONE, STATE_RUN, STATE_STOP } nextState;
    ut::InterruptState lock = ut::LockInterrupts();

    if (!self->mIsActive) {
        lock.Unlock();
        return;
    }

    nextState = STATE_NONE;
    /* first update after the start */
    if ((self->mSyncFlag & Voice::SYNC_AX_SRC_INITIAL) && self->mIsStarting && !self->mIsStarted) {
        self->CalcAxSrc(true);
        nextState = STATE_RUN;

        self->mIsStarted = true;
        self->mSyncFlag &= ~Voice::SYNC_AX_SRC_INITIAL;
        self->mSyncFlag &= ~Voice::SYNC_AX_SRC;
    }

    if (self->mIsStarted) {
        if ((self->mSyncFlag & Voice::SYNC_AX_VOICE) && self->mIsStarting) {
            /* the pause state has changed */
            if (self->mIsPause) {
                nextState = STATE_STOP;
                self->mIsPausing = true;
            } else {
                nextState = STATE_RUN;
                self->mIsPausing = false;
            }

            self->mSyncFlag &= ~Voice::SYNC_AX_VOICE;
        }

        self->SyncAxVoice();
    }

    /* all DSP voices are switched together */
    switch (nextState) {
    case STATE_NONE:
        break;
    case STATE_RUN:
        self->RunAllAxVoice();
        break;
    case STATE_STOP:
        self->StopAllAxVoice();
        break;
    }
    lock.Unlock();
}
