/* lib/libs/nw4r_snd_snd_mmlparser__802011F8.c: ParseAllocTrack__Q44nw4r3snd6detail9MmlParserFPCvUlPUl. Belongs to lib/libs/nw4r_snd_snd_mmlparser.c, kept apart because its declarations differ from its neighbours'. */
/* 802011F8 size 0x3C likely: vtable 802A3168, MML command switch */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
#include "wb/lib_r4g.h"

using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

#define CMD_RESERVE_TRACKS 0xFE

/* A sequence may start with a command that lists the tracks it needs, one bit
   for each. Without it only the first track is used. Returns the offset at
   which the music itself begins. */
ulong MmlParser::ParseAllocTrack(const void* base, ulong offset, ulong* allocTrack) {
    const u8* command = (const u8*)(offset + (u32)base);

    if (command[0] != CMD_RESERVE_TRACKS) {
        *allocTrack = 1;
        return offset;
    }

    ulong tracks = command[1];
    tracks <<= 8;
    tracks |= command[2];
    *allocTrack = tracks;
    return offset + 3;
}
