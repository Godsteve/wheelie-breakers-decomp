/* lib/libs/nw4r_snd_snd_seqtrack__802040BC.c: nw4r_snd_SeqTrack_InitParam. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 802040BC size 0x1AC likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Gives all settings of a track their start values. */
extern "C" void nw4r_snd_SeqTrack_InitParam(SeqTrack* self) {
    SeqTrack::ParserTrackParam& param = self->mParserTrackParam;

    /* values that the game can change */
    self->mExtVolume = 1.0f;
    self->mExtPitch = 1.0f;
    self->mExtPan = 0.0f;
    self->mExtSurroundPan = 0.0f;
    self->mPanRange = 1.0f;
    self->mExtLpfFreq = 0.0f;
    self->mExtMainSend = 0.0f;
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        self->mExtFxSend[i] = 0.0f;
    }
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        self->mExtRemoteSend[i] = 0.0f;
        self->mExtRemoteFxSend[i] = 0.0f;
    }

    /* position in the command data and state of the parser */
    param.baseAddr = NULL;
    param.currentAddr = NULL;
    param.cmpFlag = true;
    param.noteWaitFlag = true;
    param.tieFlag = false;
    param.oneNoteAtATime = false;
    param.callStackDepth = 0;
    param.wait = 0;
    param.muteFlag = false;
    param.silenceFlag = false;
    param.noteFinishWait = false;
    param.portaFlag = false;
    param.damperFlag = false;
    /* instrument and slow oscillation */
    param.bankNo = 0;
    param.prgNo = 0;
    param.lfoParam.Init();
    param.lfoTarget = Channel::LFO_TARGET_PITCH;
    param.sweepPitch = 0.0f;
    /* volume and position; 127 is the largest volume */
    param.volume.InitValue(127);
    param.pan.InitValue(0);
    param.surroundPan.InitValue(0);
    param.volume2 = 127;
    param.velocityRange = 127;
    param.pitchBend = 0;
    param.bendRange = SeqTrack::DEFAULT_BENDRANGE;
    param.initPan = 0;
    param.transpose = 0;
    param.priority = SeqTrack::DEFAULT_PRIORITY;
    param.portaKey = SeqTrack::DEFAULT_PORTA_KEY;
    param.portaTime = 0;
    /* 0xFF: use the volume curve of the instrument */
    param.attack = 0xFF;
    param.decay = 0xFF;
    param.sustain = 0xFF;
    param.release = 0xFF;
    param.holdTime = 0xFF;
    /* outputs and filter */
    param.mainSend = 127;
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        param.fxSend[i] = 0;
    }
    param.lpfFreq = 64;

    for (int i = 0; i < SeqTrack::VARIABLE_NUM; i++) {
        /* variables of the track */
        self->mTrackVariable[i] = SeqTrack::DEFAULT_VARIABLE_VALUE;
    }
}
