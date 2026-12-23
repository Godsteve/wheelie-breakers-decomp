/* lib/libs/nw4r_snd_snd_seqtrack__80204F7C.c: nw4r_snd_SeqTrack_NoteOn. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 80204F7C size 0x40C likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

static const int NO_ENVELOPE_VALUE = 0x7F; /* greater values mean: keep what the instrument says */

/* Gives a channel its key and volume. The volume follows the square of the velocity. */
inline void SetKeyAndVelocity(Channel* channel, int key, int velocity) {
    channel->SetKey(static_cast<u8>(key));
    f32 volume = velocity / 127.0f;
    channel->SetInitVolume(volume * volume);
}
/* Starts a note and returns its channel, or NULL if no channel was free. A tied note does not start again: the note
 * that sounds just gets the new key and volume. The same goes for a track that plays only one note at a time.
 * After that the settings of the track (envelope, pitch slide, silence, pan) are passed on to the channel. */
extern "C" Channel* nw4r_snd_SeqTrack_NoteOn(SeqTrack* self, int key, int velocity, s32 length, bool isTied) {
    SoundThreadLock lock;
    velocity = velocity * self->mParserTrackParam.velocityRange / 127;
    SeqPlayer* player = self->GetSeqPlayer();
    Channel* channel = NULL;

    if (isTied) {
        channel = self->GetLastChannel();
        if (channel != NULL) {
            SetKeyAndVelocity(channel, key, velocity);
        }
    }
    if (self->mParserTrackParam.oneNoteAtATime) {
        channel = self->GetLastChannel();
        if (channel != NULL) {
            if (channel->IsRelease()) {
                /* the old note is already fading out, so a new one is needed */
                channel->Stop();
                channel = NULL;
            } else {
                SetKeyAndVelocity(channel, key, velocity);
                channel->SetLength(length);
            }
        }
    }

    if (channel == NULL) {
        NoteOnInfo info = {
            self->mParserTrackParam.prgNo,
            key,
            velocity,
            isTied ? -1 : length, /* a tied note does not end by itself */
            self->mParserTrackParam.initPan,
            player->GetParserPlayerParam().priority + self->GetParserTrackParam().priority,
            self->mPlayer->GetVoiceOutCount(),
            nw4r_snd_SeqTrack_ChannelCallbackFunc,
            reinterpret_cast<u32>(self),
        };
        channel = self->mPlayer->NoteOn(self->mParserTrackParam.bankNo, info);
        if (channel == NULL) {
            lock.Unlock();
            return NULL;
        }
        /* some instruments must not sound together, like the open and the closed hi-hat */
        if (channel->SubstituteId() > 0) {
            for (Channel* other = self->mChannelList; other != NULL; other = other->GetNextTrackChannel()) {
                if (other->SubstituteId() == channel->SubstituteId()) {
                    other->Release();
                }
            }
        }
        self->AddChannel(channel);
    }

    if (self->mParserTrackParam.attack <= NO_ENVELOPE_VALUE) {
        channel->SetAttack(self->mParserTrackParam.attack);
    }
    if (self->mParserTrackParam.decay <= NO_ENVELOPE_VALUE) {
        channel->SetDecay(self->mParserTrackParam.decay);
    }
    if (self->mParserTrackParam.sustain <= NO_ENVELOPE_VALUE) {
        channel->SetSustain(self->mParserTrackParam.sustain);
    }
    if (self->mParserTrackParam.release <= NO_ENVELOPE_VALUE) {
        channel->SetRelease(self->mParserTrackParam.release);
    }
    if (self->mParserTrackParam.holdTime <= NO_ENVELOPE_VALUE) {
        channel->SetHold(self->mParserTrackParam.holdTime);
    }

    /* with portamento the note starts at the key of the last one and slides to its own */
    f32 sweepPitch = self->mParserTrackParam.sweepPitch;
    if (self->mParserTrackParam.portaFlag) {
        sweepPitch += self->mParserTrackParam.portaKey - key;
    }
    if (self->mParserTrackParam.portaTime == 0) {
        channel->SetSweepParam(sweepPitch, length, false); /* takes as long as the note */
    } else {
        int time = self->mParserTrackParam.portaTime;
        time *= time;
        time *= sweepPitch >= 0.0f ? sweepPitch : -sweepPitch; /* a wide interval takes longer */
        time >>= 5;
        time *= 5;
        channel->SetSweepParam(sweepPitch, time, true);
    }
    self->mParserTrackParam.portaKey = key;

    channel->SetSilence(self->mParserTrackParam.silenceFlag != false, 0);
    channel->SetReleasePriorityFix(self->mPlayer->IsReleasePriorityFix());
    channel->SetPanMode(self->mPlayer->GetPanMode());
    channel->SetPanCurve(self->mPlayer->GetPanCurve());
    lock.Unlock();
    return channel;
}
