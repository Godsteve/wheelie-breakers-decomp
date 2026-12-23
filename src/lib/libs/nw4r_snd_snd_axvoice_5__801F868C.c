/* lib/libs/nw4r_snd_snd_axvoice_5__801F868C.c: SetAdpcmLoop__Q44nw4r3snd6detail7AxVoiceFPCQ44nw4r3snd6detail14AdpcmLoopParam. Belongs to lib/libs/nw4r_snd_snd_axvoice_5.c, kept apart because its declarations differ from its neighbours'. */
/* 801F868C size 0xD8 likely: wraps one AXVPB, object order, AX register writes */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the decoder state for the jump back to the loop start. Only ADPCM needs it, because each of its samples
 * depends on the two before. */
void AxVoice::SetAdpcmLoop(const AdpcmLoopParam* param) {
    ut::InterruptLock lock;
    AXPBADPCMLOOP loop;

    if (!mVpb.IsAvailable()) {
        lock.Unlock();
        return;
    }

    if (mFormat == FORMAT_ADPCM) {
        loop.loop_pred_scale = param->loop_pred_scale;
        loop.loop_yn1 = param->loop_yn1;
        loop.loop_yn2 = param->loop_yn2;
    /* uncompressed formats have no decoder state */
    } else {
        loop.loop_pred_scale = 0;
        loop.loop_yn1 = 0;
        loop.loop_yn2 = 0;
    }

    mVpb.SetVoiceAdpcmLoop(loop);
    lock.Unlock();
}
