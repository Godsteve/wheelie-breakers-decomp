/* lib/libs/nw4r_snd_snd_seqplayer_2__80202338.c: nw4r_snd_SeqPlayer_ctor. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80202338 size 0x148 likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Constructor. Sets a sequence player to its start state: stopped, normal tempo, no tracks and all variables at
 * their default. */
extern "C" SeqPlayer* nw4r_snd_SeqPlayer_ctor(SeqPlayer* self) {
    nw4r_snd_BasicPlayer_ctor(self);
    InitNode(self->mDisposeCallbackLink);
    InitNode(self->node);
    SetPlayerVtables(self, nw4r_snd_SeqPlayer_vtable);
    self->mActiveFlag = false;
    self->mStartedFlag = false;
    self->mPauseFlag = false;
    self->mReleasePriorityFixFlag = false;
    /* position in time and number of steps to skip */
    self->mTempoRatio = 1.0f;
    self->mTickFraction = 0.0f;
    self->mSkipTickCounter = 0;
    self->mSkipTimeCounter = 0.0f;
    self->mPanRange = 1.0f;
    self->mTickCounter = 0;
    self->mVoiceOutCount = 0;
    /* no callback for commands of the game */
    self->userCommandCallback_ = NULL;
    self->userCommandArg_ = NULL;
    /* settings that the sequence itself can change */
    self->mParserParam.tempo = SeqPlayer::DEFAULT_TEMPO;
    self->mParserParam.timebase = SeqPlayer::DEFAULT_TIMEBASE;
    self->mParserParam.volume = 127;
    self->mParserParam.priority = SeqPlayer::DEFAULT_PRIORITY;
    self->mParserParam.callback = NULL;
    for (int i = 0; i < SeqPlayer::LOCAL_VARIABLE_NUM; i++) {
        self->mLocalVariable[i] = SeqPlayer::DEFAULT_VARIABLE_VALUE;
    }
    for (int i = 0; i < SeqPlayer::TRACK_NUM; i++) {
        self->mTracks[i] = NULL;
    }
    return self;
}
