/* lib/libs/nw4r_snd_snd_mmlparser__80201074.c: nw4r_snd_MmlParser_NoteOnCommandProc. Belongs to lib/libs/nw4r_snd_snd_mmlparser.c, kept apart because its declarations differ from its neighbours'. */
/* 80201074 size 0x18 likely: vtable 802A3168, MML command switch */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Starts a note on the track. The parser calls this for every note in the sequence. */
extern "C" Channel* nw4r_snd_MmlParser_NoteOnCommandProc(const MmlParser* self, MmlSeqTrack* track, int key, int velocity, s32 length, bool tie) {
    return track->NoteOn(key, velocity, length, tie);
}
