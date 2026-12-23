/* lib/libs/nw4r_snd_snd_soundsystem__8020C0D4.c: InitSoundSystem__Q34nw4r3snd11SoundSystemFRCQ44nw4r3snd11SoundSystem16SoundSystemParamPvUl. Belongs to lib/libs/nw4r_snd_snd_soundsystem.c, kept apart because its declarations differ from its neighbours'. */
/* 8020C0D4 size 0x1B8 likely: OSRegisterVersion of NW4R snd, sets all managers up */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

class RemoteSpeakerManager;
class TaskThread;
extern "C" bool lbl_803B28B8; /* sInitialized, private to the file of the sound system */
#define sInitialized lbl_803B28B8
extern "C" {
extern const char* NW4R_SND_Version_;
extern int sMaxVoices__Q34nw4r3snd11SoundSystem;
extern u8 sTaskThread__Q34nw4r3snd11SoundSystem[0x330];
void OSRegisterVersion(const char* version);
void SCInit(void);
u32 SCCheckStatus(void);
u8 SCGetSoundMode(void);
int AXGetMaxVoices(void);
void SetOutputMode__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd10OutputMode(AxManager* self, OutputMode mode);
RemoteSpeakerManager* GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(void);
void Setup__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(RemoteSpeakerManager* self);
u32 nw4r_snd_AxVoiceManager_GetRequiredMemSize(AxVoiceManager* self, int voices);
void Setup__Q44nw4r3snd6detail14AxVoiceManagerFPvUl(AxVoiceManager* self, void* buffer, u32 size);
u32 nw4r_snd_VoiceManager_GetRequiredMemSize(VoiceManager* self, int voices);
void nw4r_snd_VoiceManager_Setup(VoiceManager* self, void* buffer, u32 size);
ChannelManager* GetInstance__Q44nw4r3snd6detail14ChannelManagerFv(void);
u32 nw4r_snd_ChannelManager_GetRequiredMemSize(ChannelManager* self, int voices);
void InitSeqPlayer__Q44nw4r3snd6detail9SeqPlayerFv(void);
bool Create__Q44nw4r3snd6detail10TaskThreadFlPvUl(void* self, s32 priority, void* stack, u32 stackSize);
bool Create__Q44nw4r3snd6detail11SoundThreadFlPvUl(SoundThread* self, s32 priority, void* stack, u32 stackSize);
}
#define sMaxVoices sMaxVoices__Q34nw4r3snd11SoundSystem

static const u32 SETTINGS_BUSY = 1; /* the system settings are still being read */
enum { SOUND_MODE_MONO, SOUND_MODE_STEREO, SOUND_MODE_SURROUND };

inline void SetOutputMode(int mode) { SetOutputMode__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd10OutputMode(&AxManager::GetInstance(), static_cast<OutputMode>(mode)); }

/* Starts the whole sound library; further calls do nothing. The output (mono, stereo, surround) is taken from the
 * settings of the Wii. The work memory is cut into pieces one after the other: the stacks of the two threads, then the
 * hardware voices, the voices and the channels. */
void SoundSystem::InitSoundSystem(const SoundSystemParam& param, void* workMem, ulong) {
    if (sInitialized) {
        return;
    }
    sInitialized = true;

    OSRegisterVersion(NW4R_SND_Version_);
    AxManager::GetInstance().Init();

    SCInit();
    while (SCCheckStatus() == SETTINGS_BUSY) {
    }
    switch (SCGetSoundMode()) {
    case SOUND_MODE_MONO:
        SetOutputMode(3);
        break;
    case SOUND_MODE_STEREO:
        SetOutputMode(0);
        break;
    case SOUND_MODE_SURROUND:
        SetOutputMode(2);
        break;
    default:
        SetOutputMode(0);
        break;
    }
    Setup__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv());

    u8* work = static_cast<u8*>(workMem);
    void* dvdThreadStack = work;
    work += param.dvdThreadStackSize;
    void* soundThreadStack = work;
    work += param.soundThreadStackSize;

    sMaxVoices = AXGetMaxVoices();

    void* axVoiceWork = work;
    work += nw4r_snd_AxVoiceManager_GetRequiredMemSize(&AxVoiceManager::GetInstance(), sMaxVoices);
    Setup__Q44nw4r3snd6detail14AxVoiceManagerFPvUl(&AxVoiceManager::GetInstance(), axVoiceWork, nw4r_snd_AxVoiceManager_GetRequiredMemSize(&AxVoiceManager::GetInstance(), sMaxVoices));

    void* voiceWork = work;
    work += nw4r_snd_VoiceManager_GetRequiredMemSize(&VoiceManager::GetInstance(), sMaxVoices);
    nw4r_snd_VoiceManager_Setup(&VoiceManager::GetInstance(), voiceWork, nw4r_snd_VoiceManager_GetRequiredMemSize(&VoiceManager::GetInstance(), sMaxVoices));

    void* channelWork = work;
    work += nw4r_snd_ChannelManager_GetRequiredMemSize(GetInstance__Q44nw4r3snd6detail14ChannelManagerFv(), sMaxVoices);
    nw4r_snd_ChannelManager_Setup(GetInstance__Q44nw4r3snd6detail14ChannelManagerFv(), channelWork, nw4r_snd_ChannelManager_GetRequiredMemSize(GetInstance__Q44nw4r3snd6detail14ChannelManagerFv(), sMaxVoices));

    InitSeqPlayer__Q44nw4r3snd6detail9SeqPlayerFv();
    Create__Q44nw4r3snd6detail10TaskThreadFlPvUl(sTaskThread__Q34nw4r3snd11SoundSystem, param.dvdThreadPriority, dvdThreadStack, param.dvdThreadStackSize);
    Create__Q44nw4r3snd6detail11SoundThreadFlPvUl(&SoundThread::GetInstance(), param.soundThreadPriority, soundThreadStack, param.soundThreadStackSize);
}
