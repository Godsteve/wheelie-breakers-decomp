/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
int OSReceiveMessage(void* queue, void* message, int flags);
u32 OSGetTick(void);

void FreeAllReservedAxVoice__Q44nw4r3snd6detail14AxVoiceManagerFv(AxVoiceManager& self);
void Update__Q44nw4r3snd6detail9AxManagerFv(AxManager& self);
void nw4r_snd_VoiceManager_UpdateAllVoices(VoiceManager& self);
ChannelManager* GetInstance__Q44nw4r3snd6detail14ChannelManagerFv();
u16 CalcRandom__Q44nw4r3snd6detail4UtilFv();
}
/* Main loop of the sound thread. A message from the DSP library arrives for each audio frame and starts one
 * update of all sounds. Another message ends the thread. */
void SoundThread::SoundThreadProc() {
    void* message;

    while (true) {
        OSReceiveMessage(mMsgQueue, &message, 1 /* OS_MSG_BLOCKING */);

        /* a new audio frame */
        if ((u32)message == MSG_AX_CALLBACK) {
            ut::MutexLock lock(mMutex);

            for (SoundFrameCallbackList::Iterator it = mSoundFrameCallbackList.GetBeginIter(); it != mSoundFrameCallbackList.GetEndIter();) {
                SoundFrameCallbackList::Iterator current = it++;
                current->OnBeginSoundFrame();
            }

            /* measure how long the update takes */
            u32 startTick = OSGetTick();
            FreeAllReservedAxVoice__Q44nw4r3snd6detail14AxVoiceManagerFv(AxVoiceManager::GetInstance());
            Update__Q44nw4r3snd6detail9AxManagerFv(AxManager::GetInstance());

            for (PlayerCallbackList::Iterator it = mPlayerCallbackList.GetBeginIter(); it != mPlayerCallbackList.GetEndIter();) {
                PlayerCallbackList::Iterator current = it++;
                /* sequences, streams and wave sounds */
                current->OnUpdateFrameSoundThread();
            }

            nw4r_snd_ChannelManager_UpdateAllChannel(GetInstance__Q44nw4r3snd6detail14ChannelManagerFv());
            /* keeps the random numbers changing */
            CalcRandom__Q44nw4r3snd6detail4UtilFv();
            nw4r_snd_VoiceManager_UpdateAllVoices(VoiceManager::GetInstance());
            /* end of the measured part */
            mProcessTick = OSGetTick() - startTick;

            for (SoundFrameCallbackList::Iterator it = mSoundFrameCallbackList.GetBeginIter(); it != mSoundFrameCallbackList.GetEndIter();) {
                SoundFrameCallbackList::Iterator current = it++;
                current->OnEndSoundFrame();
            }
            lock.Unlock();
        /* end of the thread: all players must stop */
        } else if ((u32)message == MSG_SHUTDOWN) {
            for (PlayerCallbackList::Iterator it = mPlayerCallbackList.GetBeginIter(); it != mPlayerCallbackList.GetEndIter();) {
                PlayerCallbackList::Iterator current = it++;
                current->OnShutdownSoundThread();
            }
            break;
        }
    }
}
