/* lib/libs/nw4r_snd_snd_basicplayer__801FB320.c: nw4r_snd_BasicPlayer_InitParam. Belongs to lib/libs/nw4r_snd_snd_basicplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 801FB320 size 0xDC likely: vtable 802A2E38, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets all sound values of a player to neutral: full volume, normal pitch, middle position, no effects. */
extern "C" void nw4r_snd_BasicPlayer_InitParam(BasicPlayer* self) {
    self->mVolume = 1.0f;
    self->mPitch = 1.0f;
    self->mPan = 0.0f;
    self->mSurroundPan = 0.0f;
    self->mLpfFreq = 0.0f;
    self->mRemoteFilter = 0;
    self->mOutputLine = OUTPUT_LINE_MAIN;
    self->mMainOutVolume = 1.0f;
    self->mMainSend = 0.0f;
    self->mPanMode = PAN_MODE_DUAL;
    self->mPanCurve = PAN_CURVE_SQRT;

    for (int i = 0; i < AUX_BUS_NUM; i++) {
        /* nothing goes to the effect buses */
        self->mFxSend[i] = 0.0f;
    }
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        /* values for the speakers of the four remotes */
        self->mRemoteOutVolume[i] = 1.0f;
        self->mRemoteSend[i] = 0.0f;
        self->mRemoteFxSend[i] = 0.0f;
    }
    for (int i = 0; i < 4; i++) {
        /* values for each of the four tracks */
        self->mTrackParam[i].volume = 1.0f;
        self->mTrackParam[i].pitch = 1.0f;
        self->mTrackParam[i].pan = 0.0f;
        self->mTrackParam[i].surroundPan = 0.0f;
        self->mTrackParam[i].fxSend = 0.0f;
        self->mTrackParam[i].lpf = 0.0f;
    }
}
