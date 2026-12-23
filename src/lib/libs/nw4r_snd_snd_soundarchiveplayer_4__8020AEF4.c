/* lib/libs/nw4r_snd_snd_soundarchiveplayer_4__8020AEF4.c: nw4r_snd_SoundArchivePlayer_SeqNoteOnCallback_NoteOn. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_4.c, kept apart because its declarations differ from its neighbours'. */
/* 8020AEF4 size 0x128 likely: vtable 802A3340, object order */
#include "wb/libs.h"

s32 detail_GetFileWaveDataAddress__Q34nw4r3snd18SoundArchivePlayerCFUl(void *arg0, s32 arg1);
s32 nw4r_snd_SoundArchivePlayer_detail_GetFileAddress(void *arg0, s32 arg1);
/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
struct BankWork {
    const void* reader[3];       /* 0x0 */
    const void* waveDataAddress; /* 0xC */
};
BankWork* __ct__Q44nw4r3snd6detail4BankFPCv(BankWork* self, const void* bankData);
BankWork* __dt__Q44nw4r3snd6detail4BankFv(BankWork* self, int inCharge);
Channel* nw4r_snd_Bank_NoteOn(const BankWork* self, const NoteOnInfo* info);
}
/* Starts a note of a sequence. Finds the instrument bank of the sequence in the archive and plays the note with
 * it. Returns NULL when the archive or the data is not available. bankNo is not used. */
extern "C" Channel* nw4r_snd_SoundArchivePlayer_SeqNoteOnCallback_NoteOn(SoundArchivePlayer::SeqNoteOnCallback* self, SeqPlayer* player, int bankNo,
                                                                         const NoteOnInfo* info) {
    if (!(self->mSoundArchivePlayer->mSoundArchive == NULL ? false : self->mSoundArchivePlayer->mSoundArchive->IsAvailable())) {
        return NULL;
    }

    const SoundArchive* archive = self->mSoundArchivePlayer->mSoundArchive;
    /* from the sequence to its bank and to the file of the bank */
    SoundArchive::SeqSoundInfo seqSoundInfo;
    if (!archive->detail_ReadSeqSoundInfo(player->mId, &seqSoundInfo)) {
        return NULL;
    }
    SoundArchive::BankInfo bankInfo;
    if (!archive->detail_ReadBankInfo(seqSoundInfo.bankId, &bankInfo)) {
        return NULL;
    }
    const void* bankData = nw4r_snd_SoundArchivePlayer_detail_GetFileAddress(self->mSoundArchivePlayer, bankInfo.fileId);
    if (bankData == NULL) {
        return NULL;
    }

    /* a bank object that only lives during this call */
    BankWork bank;
    __ct__Q44nw4r3snd6detail4BankFPCv(&bank, bankData);
    const void* waveData = detail_GetFileWaveDataAddress__Q34nw4r3snd18SoundArchivePlayerCFUl(self->mSoundArchivePlayer, bankInfo.fileId);
    if (waveData == NULL) {
        __dt__Q44nw4r3snd6detail4BankFv(&bank, -1);
        return NULL;
    }
    /* the samples are stored apart from the instruments */
    bank.waveDataAddress = waveData;
    Channel* channel = nw4r_snd_Bank_NoteOn(&bank, info);
    __dt__Q44nw4r3snd6detail4BankFv(&bank, -1);
    return channel;
}
