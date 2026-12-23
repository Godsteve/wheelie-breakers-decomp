/* lib/libs/nw4r_snd_snd_voice_3__80212CCC.c: nw4r_snd_Voice_CalcMixParam. Belongs to lib/libs/nw4r_snd_snd_voice_3.c, kept apart because its declarations differ from its neighbours'. */
/* 80212CCC size 0xB88 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" void TransformDpl2Pan__Q44nw4r3snd6detail7AxVoiceFPfPfff(Voice* self, f32* pan, f32* surroundPan, f32 inPan, f32 inSurroundPan);

/* Works out how loud one hardware voice has to be on every output: left, right and surround of the television, the
 * same three for each of the effects A, B and C, and the speakers of the four Wii Remotes.
 * The position of the sound (pan) decides how the volume is shared between the outputs, and the output mode of the
 * console decides which outputs exist at all. */
extern "C" void nw4r_snd_Voice_CalcMixParam(Voice* self, int channel, int voice, AxVoice::MixParam* mix, AxVoice::RemoteMixParam* remoteMix) {
    f32 outVolume = 0.0f;
    f32 mainSend = 0.0f;
    f32 fxSendA = 0.0f;
    f32 fxSendB = 0.0f;
    f32 fxSendC = 0.0f;
    if (self->mOutputLineFlag & OUTPUT_LINE_MAIN) {
        outVolume = self->mMainOutVolume;
        mainSend = self->mMainSend;
        fxSendA = ut::Clamp(self->mFxSend[AUX_A] + self->mVoiceOutParam[voice].fxSend, 0.0f, 1.0f);
        fxSendB = self->mFxSend[AUX_B];
        fxSendC = self->mFxSend[AUX_C];
    }
    f32 mainVolume = outVolume * mainSend;
    f32 volumeA = outVolume * fxSendA;
    f32 volumeB = outVolume * fxSendB;
    f32 volumeC = outVolume * fxSendC;

    f32 remoteVolume[WPAD_MAX_CONTROLLERS];
    f32 remoteFxVolume[WPAD_MAX_CONTROLLERS];
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        f32 outVolume = 0.0f;
        f32 send = 0.0f;
        f32 fxSend = 0.0f;
        if (self->mOutputLineFlag & (OUTPUT_LINE_REMOTE_N << i)) {
            outVolume = self->mRemoteOutVolume[i];
            send = self->mRemoteSend[i];
            fxSend = self->mRemoteFxSend[i];
        }
        remoteVolume[i] = outVolume * send;
        remoteFxVolume[i] = outVolume * fxSend;
    }

    /* the nine pan curves are three shapes, each of them plain, with full volume in the middle, or also limited */
    f32 left, right, middle, front, rear;
    Util::PanInfo panInfo;
    switch (self->mPanCurve) {
    case PAN_CURVE_SQRT:
        panInfo.curve = Util::PAN_CURVE_SQRT;
        break;
    case PAN_CURVE_SQRT_0DB:
        panInfo.curve = Util::PAN_CURVE_SQRT;
        panInfo.centerZero = true;
        break;
    case PAN_CURVE_SQRT_0DB_CLAMP:
        panInfo.curve = Util::PAN_CURVE_SQRT;
        panInfo.centerZero = true;
        panInfo.zeroClamp = true;
        break;
    case PAN_CURVE_SINCOS:
        panInfo.curve = Util::PAN_CURVE_SINCOS;
        break;
    case PAN_CURVE_SINCOS_0DB:
        panInfo.curve = Util::PAN_CURVE_SINCOS;
        panInfo.centerZero = true;
        break;
    case PAN_CURVE_SINCOS_0DB_CLAMP:
        panInfo.curve = Util::PAN_CURVE_SINCOS;
        panInfo.centerZero = true;
        panInfo.zeroClamp = true;
        break;
    case PAN_CURVE_LINEAR:
        panInfo.curve = Util::PAN_CURVE_LINEAR;
        break;
    case PAN_CURVE_LINEAR_0DB:
        panInfo.curve = Util::PAN_CURVE_LINEAR;
        panInfo.centerZero = true;
        break;
    case PAN_CURVE_LINEAR_0DB_CLAMP:
        panInfo.curve = Util::PAN_CURVE_LINEAR;
        panInfo.centerZero = true;
        panInfo.zeroClamp = true;
        break;
    default:
        panInfo.curve = Util::PAN_CURVE_SQRT;
        break;
    }

    if (self->mChannelCount > 1 && self->mPanMode == PAN_MODE_BALANCE) {
        /* stereo sound in balance mode: every channel stays on its own side and only gets louder or softer */
        f32 pan = self->mPan + self->mVoiceOutParam[voice].pan;
        f32 surroundPan = self->mSurroundPan + self->mVoiceOutParam[voice].surroundPan;
        if (channel == 0) {
            left = Util::CalcPanRatio(pan, panInfo);
            right = 0.0f;
        } else if (channel == 1) {
            left = 0.0f;
            right = Util::CalcPanRatio(-pan, panInfo);
        }
        front = Util::CalcSurroundPanRatio(surroundPan, panInfo);
        rear = Util::CalcSurroundPanRatio(2.0f - surroundPan, panInfo);
    } else {
        /* every channel is a sound source of its own; those of a stereo sound start at the far left and right */
        f32 channelPan = 0.0f;
        f32 pan, surroundPan;
        if (self->mChannelCount == 2) {
            if (channel == 0) {
                channelPan = -1.0f;
            }
            if (channel == 1) {
                channelPan = 1.0f;
            }
        }
        switch (AxManager::GetInstance().GetOutputMode()) {
        case OUTPUT_MODE_DPL2:
            TransformDpl2Pan__Q44nw4r3snd6detail7AxVoiceFPfPfff(self, &pan, &surroundPan, self->mPan + channelPan + self->mVoiceOutParam[voice].pan,
                                                                self->mSurroundPan + self->mVoiceOutParam[voice].surroundPan);
            break;
        case OUTPUT_MODE_STEREO:
        case OUTPUT_MODE_SURROUND:
        case OUTPUT_MODE_MONO:
        default:
            pan = self->mPan + channelPan + self->mVoiceOutParam[voice].pan;
            surroundPan = self->mSurroundPan + self->mVoiceOutParam[voice].surroundPan;
            break;
        }
        left = Util::CalcPanRatio(pan, panInfo);
        right = Util::CalcPanRatio(-pan, panInfo);
        front = Util::CalcSurroundPanRatio(surroundPan, panInfo);
        rear = Util::CalcSurroundPanRatio(2.0f - surroundPan, panInfo);
    }

    f32 surroundVolume = Util::CalcVolumeRatio(-3.0f);
    middle = 0.5f * (left + right);

    f32 mainL, mainR, mainS;
    f32 auxAL, auxAR, auxAS;
    f32 auxBL, auxBR, auxBS;
    f32 auxCL, auxCR, auxCS;
    /* Dolby Pro Logic II has two rear channels. There is no separate place for the right one: the surround values hold
     * the left one, and the values of effect C, which does not exist in this mode, hold the right one. */
    f32& mainRearL = mainS;
    f32& mainRearR = auxCL;
    f32& auxARearL = auxAS;
    f32& auxARearR = auxCR;
    f32& auxBRearL = auxBS;
    f32& auxBRearR = auxCS;

    switch (AxManager::GetInstance().GetOutputMode()) {
    case OUTPUT_MODE_STEREO:
        mainL = mainVolume * left;
        mainR = mainVolume * right;
        mainS = 0.0f;
        auxAL = volumeA * left;
        auxAR = volumeA * right;
        auxAS = 0.0f;
        auxBL = volumeB * left;
        auxBR = volumeB * right;
        auxBS = 0.0f;
        auxCL = volumeC * left;
        auxCR = volumeC * right;
        auxCS = 0.0f;
        break;
    case OUTPUT_MODE_MONO:
        mainL = mainVolume * middle;
        mainR = mainVolume * middle;
        mainS = 0.0f;
        auxAL = volumeA * middle;
        auxAR = volumeA * middle;
        auxAS = 0.0f;
        auxBL = volumeB * middle;
        auxBR = volumeB * middle;
        auxBS = 0.0f;
        auxCL = volumeC * middle;
        auxCR = volumeC * middle;
        auxCS = 0.0f;
        break;
    case OUTPUT_MODE_SURROUND: {
        f32 frontLeft = left * front;
        f32 frontRight = right * front;
        f32 surround = surroundVolume * rear;
        mainL = mainVolume * frontLeft;
        mainR = mainVolume * frontRight;
        mainS = mainVolume * surround;
        auxAL = volumeA * frontLeft;
        auxAR = volumeA * frontRight;
        auxAS = volumeA * surround;
        auxBL = volumeB * frontLeft;
        auxBR = volumeB * frontRight;
        auxBS = volumeB * surround;
        auxCL = volumeC * frontLeft;
        auxCR = volumeC * frontRight;
        auxCS = volumeC * surround;
        break;
    }
    case OUTPUT_MODE_DPL2: {
        f32 frontLeft = left * front;
        f32 frontRight = right * front;
        f32 rearLeft = left * rear;
        f32 rearRight = right * rear;
        mainL = mainVolume * frontLeft;
        mainR = mainVolume * frontRight;
        mainRearL = mainVolume * rearLeft;
        mainRearR = mainVolume * rearRight;
        auxAL = volumeA * frontLeft;
        auxAR = volumeA * frontRight;
        auxARearL = volumeA * rearLeft;
        auxARearR = volumeA * rearRight;
        auxBL = volumeB * frontLeft;
        auxBR = volumeB * frontRight;
        auxBRearL = volumeB * rearLeft;
        auxBRearR = volumeB * rearRight;
        break;
    }
    default:
        break;
    }

    /* the speaker of a Wii Remote is mono */
    f32 remote[WPAD_MAX_CONTROLLERS];
    f32 remoteFx[WPAD_MAX_CONTROLLERS];
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        remote[i] = middle * remoteVolume[i];
        remoteFx[i] = middle * remoteFxVolume[i];
    }

    mix->vL = CalcMixVolume(mainL);
    mix->vR = CalcMixVolume(mainR);
    mix->vS = CalcMixVolume(mainS);
    mix->vAuxAL = CalcMixVolume(auxAL);
    mix->vAuxAR = CalcMixVolume(auxAR);
    mix->vAuxAS = CalcMixVolume(auxAS);
    mix->vAuxBL = CalcMixVolume(auxBL);
    mix->vAuxBR = CalcMixVolume(auxBR);
    mix->vAuxBS = CalcMixVolume(auxBS);
    mix->vAuxCL = CalcMixVolume(auxCL);
    mix->vAuxCR = CalcMixVolume(auxCR);
    mix->vAuxCS = CalcMixVolume(auxCS);

    /* effects for the Wii Remotes are worked out above, but never used */
    remoteMix->vMain0 = CalcMixVolume(remote[0]);
    remoteMix->vAux0 = 0;
    remoteMix->vMain1 = CalcMixVolume(remote[1]);
    remoteMix->vAux1 = 0;
    remoteMix->vMain2 = CalcMixVolume(remote[2]);
    remoteMix->vAux2 = 0;
    remoteMix->vMain3 = CalcMixVolume(remote[3]);
    remoteMix->vAux3 = 0;
}
