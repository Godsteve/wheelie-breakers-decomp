/* lib/libs/nw4r_snd_snd_seqplayer_2__802025FC.c: nw4r_snd_SeqPlayer_InitParam. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802025FC size 0x120 likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Resets the player before a new sequence. voices is the number of voices per channel, callback starts the
 * notes. */
extern "C" void nw4r_snd_SeqPlayer_InitParam(SeqPlayer* self, int voices, NoteOnCallback* callback) {
    self->BasicPlayer::InitParam();

    self->mStartedFlag = false;
    self->mPauseFlag = false;
    self->mTempoRatio = 1.0f;
    self->mSkipTickCounter = 0;
    self->mSkipTimeCounter = 0.0f;
    self->mPanRange = 1.0f;
    /* start of the sequence */
    self->mTickCounter = 0;
    self->mVoiceOutCount = voices;

    /* settings that the sequence itself can change */
    self->mParserParam.tempo = SeqPlayer::DEFAULT_TEMPO;
    self->mParserParam.timebase = SeqPlayer::DEFAULT_TIMEBASE;
    self->mParserParam.volume = 127;
    self->mParserParam.priority = SeqPlayer::DEFAULT_PRIORITY;
    self->mParserParam.callback = callback;
    self->mTickFraction = 0.0f;

    for (int i = 0; i < SeqPlayer::LOCAL_VARIABLE_NUM; i++) {
        /* variables of this sequence, then its tracks */
        self->mLocalVariable[i] = SeqPlayer::DEFAULT_VARIABLE_VALUE;
    }
    for (int i = 0; i < SeqPlayer::TRACK_NUM; i++) {
        self->mTracks[i] = NULL;
    }
}
