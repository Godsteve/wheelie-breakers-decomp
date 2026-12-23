/* lib/libs/nw4r_snd_snd_remotespeaker__80201BE8.c: SpeakerOnCallback__Q34nw4r3snd13RemoteSpeakerFll. Belongs to lib/libs/nw4r_snd_snd_remotespeaker.c, kept apart because its declarations differ from its neighbours'. */
/* 80201BE8 size 0x10C likely: WPAD speaker calls, WENC encode, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

enum WpadResult { WPAD_OK = 0, WPAD_NO_CONTROLLER = -1, WPAD_BUSY = -2, WPAD_TRANSFER_ERROR = -3 };
extern "C" {
void* GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(void);
RemoteSpeaker* GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(void* manager, int channel);
}
/* Tells the game once how its last request ended. */
inline void NotifyCallback(RemoteSpeaker* speaker, s32 channel, s32 result) {
    if (speaker->mValidCallbackFlag && speaker->mWpadCallback != NULL) {
        speaker->mWpadCallback(channel, result);
        speaker->mWpadCallback = NULL;
    }
}
/* The Wii Remote has answered the command "speaker on". If it worked, the next command makes the speaker ready to
 * play; if the controller was busy, the command is sent again. The game hears of it only when it failed, because
 * otherwise the job goes on with the play command. */
extern "C" void SpeakerOnCallback__Q34nw4r3snd13RemoteSpeakerFll(s32 channel, s32 result) {
    RemoteSpeaker* speaker = GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(), channel);
    switch (result) {
    case WPAD_OK:
        speaker->mFirstEncodeFlag = true; /* the next packet starts a new ADPCM stream */
        memset(speaker->mEncodeInfo, 0, sizeof(speaker->mEncodeInfo));
        speaker->mState = RemoteSpeaker::STATE_SPEAKER_ON;
        speaker->mInternalCommand = RemoteSpeaker::COMMAND_SPEAKER_PLAY;
        break;
    case WPAD_BUSY:
        speaker->mInternalCommand = RemoteSpeaker::COMMAND_SPEAKER_ON;
        break;
    case WPAD_TRANSFER_ERROR:
        speaker->mState = RemoteSpeaker::STATE_INVALID;
        break;
    case WPAD_NO_CONTROLLER:
        speaker->mState = RemoteSpeaker::STATE_INVALID;
        break;
    default:
        speaker->mState = RemoteSpeaker::STATE_INVALID;
        break;
    }
    if (result != WPAD_OK && result != WPAD_BUSY) {
        NotifyCallback(speaker, channel, result);
    }
    speaker->mCommandBusyFlag = false;
}
