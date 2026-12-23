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
