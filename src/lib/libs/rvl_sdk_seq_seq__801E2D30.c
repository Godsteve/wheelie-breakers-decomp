/* lib/libs/rvl_sdk_seq_seq__801E2D30.c: HBMSEQRunAudioFrame. Belongs to lib/libs/rvl_sdk_seq_seq.c, kept apart because its declarations differ from its neighbours'. */
/* 801E2D30 size 0x184 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
typedef struct Synth {
    u8 data[0x2408];
} Synth;

struct Sequence;

/* One track of a MIDI file while it plays. */
typedef struct SeqTrack {
    struct Sequence* sequence;  /* 0x00 */
    u8* start;                  /* 0x04 */
    u8* end;                    /* 0x08 */
    u8* cursor;                 /* 0x0C */
    u8  runningStatus;          /* 0x10: status byte that later events may leave out */
    f32 beatsPerSecond;         /* 0x14 */
    u32 defaultTicksPerFrame;   /* 0x18: 16.16 fixed point */
    u32 ticksPerFrame;          /* 0x1C */
    u32 ticksToNextEvent;       /* 0x20 */
    u32 state;                  /* 0x24 */
} SeqTrack;

typedef struct Sequence {
    struct Sequence* next;      /* 0x000 */
    u32 state;                  /* 0x004 */
    u16 trackCount;             /* 0x008 */
    s16 ticksPerBeat;           /* 0x00A */
    s32 activeTracks;           /* 0x00C */
    s32 reachedEnd;             /* 0x010 */
    Synth synth;                /* 0x014 */
    SeqTrack tracks[64];        /* 0x241C */
} Sequence;

enum { SEQ_STOPPED = 0, SEQ_PLAYING = 1, SEQ_LOOPING = 2, SEQ_PAUSED = 3 };

/* Reads a MIDI number of variable length: seven bits per byte, and the top
   bit is set on every byte but the last. */
static inline u32 ReadVariableLength(SeqTrack* track) {
    u32 value;
    u8 byte;

    byte = *track->cursor;
    value = byte & 0x7F;
    while (byte & 0x80) {
        track->cursor++;
        byte = *track->cursor;
        value = (value << 7) + (byte & 0x7F);
    }
    track->cursor++;
    return value;
}

extern Sequence* __SEQSequenceList;
extern s32 __SEQInitFlag;

void __HBMSEQRunEvent__FP11HBMSYNSYNTHP12_HBMSEQTRACK(Synth* synth, SeqTrack* track);
void HBMSEQSetState(Sequence* sequence, u32 state);

/* Moves all sequences forward by one sound frame. */
void HBMSEQRunAudioFrame(void) {
    SeqTrack* track;
    Sequence* sequence;
    u32 i;
    u32 ticks;

    sequence = __SEQSequenceList;
    if (__SEQInitFlag == 0) {
        return;
    }

    while (sequence != NULL) {
        if (sequence->state == SEQ_PLAYING || sequence->state == SEQ_LOOPING) {
            track = sequence->tracks;
            for (i = 0; i < sequence->trackCount; i++) {
                if (track->state == SEQ_PLAYING || track->state == SEQ_LOOPING) {
                    ticks = track->ticksPerFrame;
                    if (track->ticksToNextEvent > ticks) {
                        track->ticksToNextEvent -= ticks;
                    } else {
                        while (ticks >= track->ticksToNextEvent) {
                            ticks -= track->ticksToNextEvent;
                            __HBMSEQRunEvent__FP11HBMSYNSYNTHP12_HBMSEQTRACK(&sequence->synth, track);
                            if (track->state == SEQ_STOPPED) {
                                break;
                            }
                            track->ticksToNextEvent = ReadVariableLength(track) << 16;
                        }
                        track->ticksToNextEvent -= ticks;
                    }
                }
                track++;
            }
        }

        if (sequence->reachedEnd != 0) {
            if (sequence->state == SEQ_LOOPING) {
                /* Stopping rewinds the tracks when it is started again. */
                HBMSEQSetState(sequence, SEQ_STOPPED);
                HBMSEQSetState(sequence, SEQ_LOOPING);
            } else {
                HBMSEQSetState(sequence, SEQ_STOPPED);
            }
        }
        sequence = sequence->next;
    }
}
