/* lib/libs/nw4r_snd_snd_remotespeaker__80201810.c: nw4r_snd_RemoteSpeaker_NextCommand. Belongs to lib/libs/nw4r_snd_snd_remotespeaker.c, kept apart because its declarations differ from its neighbours'. */
/* 80201810 size 0xD4 likely: WPAD speaker calls, WENC encode, object order */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* starts the next waiting command; commands of the user come before the internal ones */
extern "C" void nw4r_snd_RemoteSpeaker_NextCommand(RemoteSpeaker* self) {
    RemoteSpeaker::SpeakerCommand command;
    if (!self->mCommandBusyFlag) {
        if (self->mUserCommand != RemoteSpeaker::COMMAND_NONE) {
            command = self->mUserCommand;
        } else {
            command = self->mInternalCommand;
        }
        self->mUserCommand = RemoteSpeaker::COMMAND_NONE;
        self->mInternalCommand = RemoteSpeaker::COMMAND_NONE;
    } else {
        return;
    }
    self->ExecCommand(command);
}
