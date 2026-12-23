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

#define TRACK_TAG 0x4D54726B    /* "MTrk" */

#define OUTPUT_RATE       32000.0f    /* samples per second */
#define SAMPLES_PER_FRAME 96.0f       /* the sequencer runs once for that many samples */
#define DEFAULT_BEATS_PER_SECOND 2.0f

/* Finds the tracks of a MIDI file and rewinds them. Tracks start at the usual
   tempo of 120 beats per minute until the file sets another one.
   Not finished: 13 of the 71 instructions differ, the size is right. */
void __HBMSEQInitTracks__FP15_HBMSEQSEQUENCEPUci(Sequence* sequence, u8* data, int trackCount) {
    SeqTrack* track;
    u32 size;
    u32 tag;
    u8* cursor;

    cursor = data;
    track = sequence->tracks;

    while (trackCount != 0) {
        for (;;) {
            /* Each block starts with four letters and its length. */
            tag = ((u32*)cursor)[0];
            size = ((u32*)cursor)[1];
            cursor += 8;
            if (tag == TRACK_TAG) {
                track->sequence = sequence;
                track->start = cursor;
                track->end = cursor + size;
                track->cursor = cursor;
                /* MIDI ticks in one frame of the sequencer. */
                track->defaultTicksPerFrame = (u32)(65536.0f * (SAMPLES_PER_FRAME / (OUTPUT_RATE / DEFAULT_BEATS_PER_SECOND / (f32)sequence->ticksPerBeat)));
                cursor += size;
                track->state = SEQ_STOPPED;
                break;
            }
            /* Skip blocks of any other kind. */
            cursor += size;
        }
        trackCount--;
        track++;
    }
}
