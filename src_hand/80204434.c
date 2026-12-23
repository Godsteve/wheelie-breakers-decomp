/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Moves the track on by one tick and carries out all commands that are due. Returns 1 while the track runs, 0
 * when it is closed and -1 at its end. */
extern "C" int nw4r_snd_SeqTrack_ParseNextTick(SeqTrack* self, bool doNoteOn) {
    SeqTrack::ParserTrackParam& param = self->mParserTrackParam;
    SoundThreadLock lock;

    if (!self->mOpenFlag) {
        lock.Unlock();
        return 0;
    }

    /* values that change slowly */
    param.volume.Update();
    param.pan.Update();
    param.surroundPan.Update();

    /* the track waits until all its notes have ended */
    if (param.noteFinishWait) {
        if (self->mChannelList != NULL) {
            lock.Unlock();
            return 1;
        }
        param.noteFinishWait = false;
    }

    /* waiting for the next command */
    if (param.wait > 0 && --param.wait > 0) {
        lock.Unlock();
        return 1;
    }

    if (param.currentAddr != NULL) {
        /* carry out commands until one of them waits */
        while (param.wait == 0 && !param.noteFinishWait) {
            if (self->Parse(doNoteOn) == PARSE_RESULT_FINISH) {
                lock.Unlock();
                return -1;
            }
        }
    }
    lock.Unlock();
    return 1;
}
