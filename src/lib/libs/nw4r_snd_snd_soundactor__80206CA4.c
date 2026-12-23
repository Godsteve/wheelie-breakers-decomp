/* lib/libs/nw4r_snd_snd_soundactor__80206CA4.c: detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc. Belongs to lib/libs/nw4r_snd_snd_soundactor.c, kept apart because its declarations differ from its neighbours'. */
/* 80206CA4 size 0x14 guess: forwards to SoundStartable slot */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* the virtual functions of the sound archive player up to the one needed here */
class PlayerInterface : public DisposeCallback {
public:
    virtual void at_0x14() = 0;
    virtual void at_0x18() = 0;
    virtual void at_0x1C() = 0;
    virtual void at_0x20() = 0;
    virtual void at_0x24() = 0;
    virtual u32 detail_ConvertLabelStringToSoundId(const char* label) = 0; // 0x28
};
/* An actor knows no names of sounds itself: the player looks them up in its archive. */
extern "C" u32 detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc(SoundActor* self, const char* label) {
    return reinterpret_cast<PlayerInterface*>(self->mSoundArchivePlayer)->detail_ConvertLabelStringToSoundId(label);
}
