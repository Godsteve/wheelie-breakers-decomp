/* lib/libs/nw4r_snd_snd_soundarchiveplayer_3__80209C3C.c: nw4r_snd_SoundArchivePlayer_detail_SetupSoundImpl. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_3.c, kept apart because its declarations differ from its neighbours'. */
/* 80209C3C size 0xA40 likely: vtable 802A3340, object order */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

typedef SoundStartable::StartInfo StartInfo;
typedef SoundStartable::StartResult StartResult;

extern "C" {
SeqSound* nw4r_snd_SeqSound_ctor(SeqSound* self, SoundInstanceManager<SeqSound>* manager, int priority, int ambientPriority);
StrmSound* nw4r_snd_StrmSound_ctor(StrmSound* self, SoundInstanceManager<StrmSound>* manager, int priority, int ambientPriority);
WaveSound* nw4r_snd_WaveSound_ctor(WaveSound* self, SoundInstanceManager<WaveSound>* manager, int priority, int ambientPriority);
StartResult nw4r_snd_SoundArchivePlayer_PrepareSeqImpl(SoundArchivePlayer* self, SeqSound* sound, const SoundArchive::SoundInfo* info, const SoundArchive::SeqSoundInfo* seqInfo,
                                                       StartInfo::StartOffsetType offsetType, int offset, const void* sequenceData, const char* startLabel);
StartResult nw4r_snd_SoundArchivePlayer_PrepareStrmImpl(SoundArchivePlayer* self, StrmSound* sound, const SoundArchive::SoundInfo* info, const SoundArchive::StrmSoundInfo* strmInfo,
                                                        StartInfo::StartOffsetType offsetType, int offset);
StartResult nw4r_snd_SoundArchivePlayer_PrepareWaveSoundImpl(SoundArchivePlayer* self, WaveSound* sound, const SoundArchive::SoundInfo* info, const SoundArchive::WaveSoundInfo* waveInfo,
                                                             StartInfo::StartOffsetType offsetType, int offset);
}
static const int ACTOR_PLAYER_COUNT = 4;

/* keeps the sound thread waiting as long as it exists */
class SoundThreadAutoLock {
public:
    SoundThreadAutoLock() { SoundThread::GetInstance().Lock(); }
    ~SoundThreadAutoLock() { SoundThread::GetInstance().Unlock(); }
};

/* one name for the constructors of the three kinds of sounds */
inline SeqSound* ConstructSound(SeqSound* sound, SoundInstanceManager<SeqSound>* manager, int priority, int ambientPriority) {
    return nw4r_snd_SeqSound_ctor(sound, manager, priority, ambientPriority);
}
inline StrmSound* ConstructSound(StrmSound* sound, SoundInstanceManager<StrmSound>* manager, int priority, int ambientPriority) {
    return nw4r_snd_StrmSound_ctor(sound, manager, priority, ambientPriority);
}
inline WaveSound* ConstructSound(WaveSound* sound, SoundInstanceManager<WaveSound>* manager, int priority, int ambientPriority) {
    return nw4r_snd_WaveSound_ctor(sound, manager, priority, ambientPriority);
}

/* The list is sorted by priority, so the least important sound stands in front. */
template <typename T> inline T* GetLeastImportantSound(SoundInstanceManager<T>& manager) {
    if (manager.mPriorityList.IsEmpty()) {
        return NULL;
    }
    return static_cast<T*>(&manager.mPriorityList.GetFront());
}

/* Creates a sound object. The number of objects is limited: if all are in use, the least important sound is stopped
 * to make room. Returns NULL if even that one is more important than the new sound. */
template <typename T> inline T* AllocSound(SoundInstanceManager<T>& manager, int priority, int ambientPriority) {
    int startPriority = ut::Clamp(priority + ambientPriority, 0, 127);
    ut::AutoMutexLock lock(manager.mMutex);

    T* sound = NULL;
    while (sound == NULL) {
        void* memory = manager.mPool.AllocImpl();
        if (memory != NULL) {
            sound = static_cast<T*>(memory);
            if (sound != NULL) {
                sound = ConstructSound(sound, &manager, priority, ambientPriority);
            }
        } else {
            T* lowest = GetLeastImportantSound(manager);
            if (lowest == NULL) {
                return NULL;
            }
            if (startPriority < lowest->CalcCurrentPlayerPriority()) {
                return NULL;
            }
            /* stopping the sound gives its object back, and this needs the lock */
            OSUnlockMutex(&manager.mMutex);
            lowest->Stop(0);
            OSLockMutex(&manager.mMutex);
        }
    }
    manager.InsertPriorityList(sound, startPriority);
    return sound;
}

/* Creates a sound object and tells it which sound it is and, if there is any, the data for the 3D calculation. */
template <typename T>
inline T* CreateSound(SoundInstanceManager<T>& manager, u32 soundId, int priority, int ambientPriority, BasicSound::AmbientInfo* ambientInfo) {
    T* sound = AllocSound(manager, priority, ambientPriority);
    if (sound == NULL) {
        return NULL;
    }
    sound->SetId(soundId);
    if (ambientInfo != NULL) {
        sound->SetAmbientInfo(*ambientInfo);
    }
    return sound;
}
inline ExternalSoundPlayer* GetActorPlayer(SoundActor* actor, int index) {
    if (index < 0 || index >= ACTOR_PLAYER_COUNT) {
        return NULL;
    }
    return &actor->mActorPlayers[index];
}

/* Prepares a sound of the archive for playing and connects it with the handle. All ways to start a sound end here.
 *   ambientInfo  data for a sound with a position in space, or NULL
 *   actor        the actor that makes the sound, or NULL
 *   holdFlag     the sound is played by a "hold" call, one that the game repeats as long as the sound should go on
 *   startInfo    values to use instead of those from the archive, or NULL
 * The sound must find a place in three lists with limited room: its player, the player of the actor, and the sound
 * objects of its kind. In each of them it can push out a less important sound. */
extern "C" StartResult nw4r_snd_SoundArchivePlayer_detail_SetupSoundImpl(SoundArchivePlayer* self, SoundHandle* handle, u32 soundId, BasicSound::AmbientInfo* ambientInfo,
                                                                         SoundActor* actor, bool holdFlag, const StartInfo* startInfo) {
    if (!(self->mSoundArchive == NULL ? false : self->mSoundArchive->IsAvailable())) {
        return SoundStartable::START_ERR_NOT_AVAILABLE;
    }
    if (handle->mSound != NULL) {
        handle->DetachSound();
    }

    SoundArchive::SoundInfo soundInfo;
    if (!self->mSoundArchive->ReadSoundInfo(soundId, &soundInfo)) {
        return SoundStartable::START_ERR_INVALID_SOUNDID;
    }

    StartInfo::StartOffsetType startOffsetType = StartInfo::START_OFFSET_TYPE_MILLISEC;
    int startOffset = 0;
    int playerPriority = soundInfo.playerPriority;
    u32 playerId = soundInfo.playerId;
    int actorPlayerIndex = soundInfo.actorPlayerIndex;
    const void* sequenceData = NULL;
    const char* startLabel = NULL;
    if (startInfo != NULL) {
        if (startInfo->enableFlag & StartInfo::ENABLE_START_OFFSET) {
            startOffsetType = startInfo->startOffsetType;
            startOffset = startInfo->startOffset;
        }
        if (startInfo->enableFlag & StartInfo::ENABLE_PLAYER_PRIORITY) {
            playerPriority = startInfo->playerPriority;
        }
        if (startInfo->enableFlag & StartInfo::ENABLE_PLAYER_ID) {
            playerId = startInfo->playerId;
        }
        if (startInfo->enableFlag & StartInfo::START_HAS_ACTOR_PLAYER) {
            actorPlayerIndex = startInfo->actorPlayerIndex;
        }
        if (startInfo->enableFlag & StartInfo::START_HAS_SONG_INFO) {
            sequenceData = startInfo->seqSoundDataAddress;
            startLabel = startInfo->seqStartLabel;
        }
    }

    /* A held sound starts a little less important: calling again must not push out the same sound that is already
     * playing. It gets its real priority at the end. */
    int priority = playerPriority;
    if (holdFlag) {
        priority--;
    }
    int ambientPriority = 0;
    if (ambientInfo != NULL) {
        ambientPriority = BasicSound::GetAmbientPriority(*ambientInfo, soundId);
    }
    int startPriority = ut::Clamp(priority + ambientPriority, 0, 127);

    ExternalSoundPlayer* actorPlayer = NULL;
    if (actor != NULL) {
        actorPlayer = GetActorPlayer(actor, actorPlayerIndex);
        if (actorPlayer == NULL) {
            return SoundStartable::START_ERR_INVALID_PARAMETER;
        }
    }

    SoundThreadAutoLock lock;
    SoundPlayer& player = self->mSoundPlayers[playerId];
    if (!player.detail_CanPlaySound(startPriority)) {
        return SoundStartable::START_ERR_LOW_PRIORITY;
    }
    if (actorPlayer != NULL && !actorPlayer->CanPlaySound(startPriority)) {
        return SoundStartable::START_ERR_LOW_PRIORITY;
    }

    BasicSound* sound;
    SeqSound* seqSound = NULL;
    StrmSound* strmSound = NULL;
    WaveSound* waveSound = NULL;
    switch (self->mSoundArchive->GetSoundType(soundId)) {
    case SOUND_TYPE_SEQ:
        seqSound = CreateSound(self->mSeqSoundManager, soundId, priority, ambientPriority, ambientInfo);
        if (seqSound == NULL) {
            return SoundStartable::START_ERR_NOT_ENOUGH_INSTANCE;
        }
        sound = seqSound;
        break;
    case SOUND_TYPE_STRM:
        strmSound = CreateSound(self->mStrmSoundManager, soundId, priority, ambientPriority, ambientInfo);
        if (strmSound == NULL) {
            return SoundStartable::START_ERR_NOT_ENOUGH_INSTANCE;
        }
        sound = strmSound;
        break;
    case SOUND_TYPE_WAVE:
        waveSound = CreateSound(self->mWaveSoundManager, soundId, priority, ambientPriority, ambientInfo);
        if (waveSound == NULL) {
            return SoundStartable::START_ERR_NOT_ENOUGH_INSTANCE;
        }
        sound = waveSound;
        break;
    default:
        return SoundStartable::START_ERR_INVALID_SOUNDID;
    }

    if (!player.detail_AppendSound(sound)) {
        sound->Shutdown();
        return SoundStartable::START_ERR_UNKNOWN;
    }

    /* from here on the sound exists: every error has to shut it down again */
    switch (self->mSoundArchive->GetSoundType(soundId)) {
    case SOUND_TYPE_SEQ: {
        player.detail_AllocPlayerHeap(seqSound);
        SoundArchive::SeqSoundInfo seqInfo;
        if (!self->mSoundArchive->detail_ReadSeqSoundInfo(soundId, &seqInfo)) {
            seqSound->Shutdown();
            return SoundStartable::START_ERR_INVALID_SOUNDID;
        }
        StartResult result = nw4r_snd_SoundArchivePlayer_PrepareSeqImpl(self, seqSound, &soundInfo, &seqInfo, startOffsetType, startOffset, sequenceData, startLabel);
        if (result != SoundStartable::START_SUCCESS) {
            seqSound->Shutdown();
            return result;
        }
        break;
    }
    case SOUND_TYPE_STRM: {
        SoundArchive::StrmSoundInfo strmInfo;
        if (!self->mSoundArchive->detail_ReadStrmSoundInfo(soundId, &strmInfo)) {
            strmSound->Shutdown();
            return SoundStartable::START_ERR_INVALID_SOUNDID;
        }
        StartResult result = nw4r_snd_SoundArchivePlayer_PrepareStrmImpl(self, strmSound, &soundInfo, &strmInfo, startOffsetType, startOffset);
        if (result != SoundStartable::START_SUCCESS) {
            strmSound->Shutdown();
            return result;
        }
        break;
    }
    case SOUND_TYPE_WAVE: {
        SoundArchive::WaveSoundInfo waveInfo;
        if (!self->mSoundArchive->detail_ReadWaveSoundInfo(soundId, &waveInfo)) {
            waveSound->Shutdown();
            return SoundStartable::START_ERR_INVALID_SOUNDID;
        }
        StartResult result = nw4r_snd_SoundArchivePlayer_PrepareWaveSoundImpl(self, waveSound, &soundInfo, &waveInfo, startOffsetType, startOffset);
        if (result != SoundStartable::START_SUCCESS) {
            waveSound->Shutdown();
            return result;
        }
        break;
    }
    default:
        sound->Shutdown();
        return SoundStartable::START_ERR_INVALID_SOUNDID;
    }

    if (actorPlayer != NULL && !actorPlayer->AppendSound(sound)) {
        sound->Shutdown();
        return SoundStartable::START_ERR_UNKNOWN;
    }
    if (actor != NULL) {
        sound->AttachSoundActor(actor);
    }
    if (holdFlag) {
        sound->SetPlayerPriority(playerPriority);
    }
    handle->detail_AttachSound(sound);
    return SoundStartable::START_SUCCESS;
}
