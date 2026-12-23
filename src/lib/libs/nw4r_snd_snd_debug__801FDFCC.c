/* lib/libs/nw4r_snd_snd_debug__801FDFCC.c: Debug_SetWarningFlag__Q24nw4r3sndFQ34nw4r3snd16DebugWarningFlagb. Belongs to lib/libs/nw4r_snd_snd_debug.c, kept apart because its declarations differ from its neighbours'. */
/* 801FDFCC size 0x80 guess: sets or clears one warning bit by index */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
namespace nw4r {
namespace snd {

enum DebugWarningFlag {
    DEBUG_WARNING_ALL,
    DEBUG_WARNING_NOT_ENOUGH_INSTANCE,
    DEBUG_WARNING_NOT_ENOUGH_SEQSOUND,
    DEBUG_WARNING_NOT_ENOUGH_STRMSOUND,
    DEBUG_WARNING_NOT_ENOUGH_WAVESOUND,
    DEBUG_WARNING_NOT_ENOUGH_SEQTRACK
};

namespace {
u32 gWarningFlag = 0x1F;    /* one bit for each kind of warning */
}

/* Switches one kind of warning, or all of them, on or off. */
void Debug_SetWarningFlag(DebugWarningFlag warning, bool enable) {
    u32 bits = 0;

    switch (warning) {
    case DEBUG_WARNING_ALL:
        bits = 0x1F;
        break;
    case DEBUG_WARNING_NOT_ENOUGH_INSTANCE:
        bits = 1 << 0;
        break;
    case DEBUG_WARNING_NOT_ENOUGH_SEQSOUND:
        bits = 1 << 1;
        break;
    case DEBUG_WARNING_NOT_ENOUGH_STRMSOUND:
        bits = 1 << 2;
        break;
    case DEBUG_WARNING_NOT_ENOUGH_WAVESOUND:
        bits = 1 << 3;
        break;
    case DEBUG_WARNING_NOT_ENOUGH_SEQTRACK:
        bits = 1 << 4;
        break;
    }

    if (enable) {
        gWarningFlag |= bits;
    } else {
        gWarningFlag &= ~bits;
    }
}

} // namespace snd
} // namespace nw4r
