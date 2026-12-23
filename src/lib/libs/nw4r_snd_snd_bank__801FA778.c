/* lib/libs/nw4r_snd_snd_bank__801FA778.c: nw4r_snd_Bank_NoteOn. Belongs to lib/libs/nw4r_snd_snd_bank.c, kept apart because its declarations differ from its neighbours'. */
/* 801FA778 size 0x1F8 likely: object order, uses BankFileReader and Channel */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
bool ReadInstInfo__Q44nw4r3snd6detail14BankFileReaderCFPQ44nw4r3snd6detail8InstInfoiii(const BankFileReader* self, InstInfo* info, int prgNo, int key, int velocity);
bool ReadWaveInfo__Q44nw4r3snd6detail14BankFileReaderCFPQ44nw4r3snd6detail8WaveInfoRCQ54nw4r3snd6detail8InstInfo16WaveDataLocationPCvPPCQ44nw4r3snd6detail8WaveInfo(
    const BankFileReader* self, WaveData* waveData, const InstInfo::WaveDataLocation& location, const void* waveDataAddress, u32* waveFileData);
}
/* Plays a note of an instrument bank. Looks up instrument and sound data for program, key and velocity, takes a
 * channel and sets it up. Returns the running channel, or NULL when something is missing. */
extern "C" Channel* nw4r_snd_Bank_NoteOn(const Bank* self, const NoteOnInfo* noteOn) {
    InstInfo inst;
    if (!ReadInstInfo__Q44nw4r3snd6detail14BankFileReaderCFPQ44nw4r3snd6detail8InstInfoiii(&self->mBankReader, &inst, noteOn->prgNo, noteOn->key, noteOn->velocity)) {
        return NULL;
    }

    /* find the sound data of the instrument */
    WaveData waveData;
    u32 waveFileData;
    if (!ReadWaveInfo__Q44nw4r3snd6detail14BankFileReaderCFPQ44nw4r3snd6detail8WaveInfoRCQ54nw4r3snd6detail8InstInfo16WaveDataLocationPCvPPCQ44nw4r3snd6detail8WaveInfo(
            &self->mBankReader, &waveData, inst.waveDataLocation, self->mWaveDataAddress, &waveFileData)) {
        return NULL;
    }

    int channelCount = ut::Min<int>(waveData.channelCount, CHANNEL_MAX);
    /* a free channel; its voices may be taken from less important sounds */
    Channel* channel = Channel::AllocChannel(channelCount, noteOn->voiceOutCount, noteOn->priority,
                                             noteOn->channelCallback, noteOn->channelCallbackData);
    if (channel == NULL) {
        return NULL;
    }

    channel->SetKey(noteOn->key);
    channel->SetOriginalKey(inst.originalKey);

    /* velocity counts squared, then the volume of the instrument is applied */
    f32 volume = noteOn->velocity / 127.0f;
    volume *= volume;
    volume *= inst.volume / 127.0f;
    channel->SetInitVolume(volume);

    channel->SetTune(inst.tune);
    /* volume curve of the instrument */
    channel->SetAttack(inst.attack);
    channel->SetHold(inst.hold);
    channel->SetDecay(inst.decay);
    channel->SetSustain(inst.sustain);
    channel->SetRelease(inst.release);

    /* 64 is the middle; the result goes from about -1 (left) to 1 (right) */
    f32 pan = (inst.pan - 64) / 63.0f;
    pan += noteOn->initPan / 63.0f;
    channel->SetInitPan(pan);
    channel->SetInitSurroundPan(0.0f);

    /* notes with the same id stop each other */
    channel->mAlternateAssignId = inst.alternateAssignId;
    channel->mIgnoreNoteOffFlag = inst.noteEndAction == InstInfo::NOTE_END_KEEPS_PLAYING;
    /* the sound data came from a callback: the channel keeps the callback and calls it when the data is no longer used */
    if (inst.waveDataLocation.type == InstInfo::WaveDataLocation::WAVE_FOUND_BY_CALLBACK) {
        channel->UseFindWaveCallback(inst.waveDataLocation.callback, waveFileData);
    }
    channel->Start(waveData, noteOn->length, 0);
    return channel;
}
