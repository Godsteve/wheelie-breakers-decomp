/* lib/libs/nw4r_snd_snd_soundarchiveplayer__802089A0.c: nw4r_snd_SoundArchivePlayer_ctor. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 802089A0 size 0x134 likely: vtable 802A3340, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
extern const void* const nw4r_snd_SoundArchivePlayer_vtable[];
extern const void* const lbl_802A3380[]; /* virtual table of SeqNoteOnCallback */
extern const void* const lbl_802A3370[]; /* virtual table of WsdCallback */
extern const void* const nw4r_snd_MmlSeqTrackAllocator_vtable[];
extern const void* const nw4r_snd_MmlParser_vtable[];
}
template <typename T> inline void InitManager(SoundInstanceManager<T>& manager) {
    manager.mPool.mNext = NULL;
    ut::LinkListNode* node = &manager.mPriorityList.mNode;
    InitNode(*node);
    manager.mPriorityList.mSize = 0;
    node->mNext = node;
    node->mPrev = node;
    OSInitMutex(&manager.mMutex);
}
/* Constructor. Creates an empty sound archive player: no archive, no sound players, and managers for sequences,
 * streams and wave sounds that have no memory yet. */
extern "C" SoundArchivePlayer* nw4r_snd_SoundArchivePlayer_ctor(SoundArchivePlayer* self) {
    InitNode(self->mDisposeCallbackLink);
    /* this class has two function tables */
    *reinterpret_cast<const void**>(reinterpret_cast<u8*>(self) + 8) = nw4r_snd_SoundArchivePlayer_vtable;
    *reinterpret_cast<const void**>(reinterpret_cast<u8*>(self) + 0xC) = nw4r_snd_SoundArchivePlayer_vtable + 5;
    self->mSoundArchive = NULL;
    self->mGroupTable = NULL;
    self->mFileManager = NULL;
    /* callbacks that start notes for sequences and wave sounds */
    self->mSeqCallback.vtable = lbl_802A3380;
    self->mSeqCallback.mSoundArchivePlayer = self;
    self->mWsdCallback.vtable = lbl_802A3370;
    self->mWsdCallback.mSoundArchivePlayer = self;
    self->userCommandCallback_ = NULL;
    self->userCommandArg_ = NULL;
    self->mSoundPlayerCount = 0;
    self->mSoundPlayers = NULL;
    /* one manager for each kind of sound */
    InitManager(self->mSeqSoundManager);
    InitManager(self->mStrmSoundManager);
    InitManager(self->mWaveSoundManager);
    /* tracks for sequences and the parser for their commands */
    SetVtable(&self->mMmlSeqTrackAllocator, nw4r_snd_MmlSeqTrackAllocator_vtable);
    self->mMmlSeqTrackAllocator.mParser = &self->mMmlParser;
    self->mMmlSeqTrackAllocator.mTrackPool.mNext = NULL;
    SetVtable(&self->mMmlParser, nw4r_snd_MmlParser_vtable);
    self->mSetupBufferAddress = NULL;
    self->mSetupBufferSize = 0;
    DisposeCallbackManager::GetInstance().RegisterDisposeCallback(self);
    return self;
}
