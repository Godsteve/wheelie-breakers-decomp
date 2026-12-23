/* lib/libs/rvl_sdk_seq_seq.c  0x801E2864-0x801E2C64. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801E2864 size 0x2E4 likely: status byte switch */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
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

extern u8 __HBMSEQMidiEventLength[128];     /* data bytes for each status byte from 0x80 on */

void HBMSYNMidiInput(Synth* synth, u8* message);

#define OUTPUT_RATE       32000.0f    /* samples per second */
#define SAMPLES_PER_FRAME 96.0f       /* the sequencer runs once for that many samples */

enum {
    MIDI_SYSEX = 0xF0,
    MIDI_SYSEX_CONTINUED = 0xF7,
    MIDI_META = 0xFF,
    META_END_OF_TRACK = 0x2F,
    META_TEMPO = 0x51
};

/* Stops a track. The sequence is over when no track is left. */
static inline void EndTrack(SeqTrack* track) {
    Sequence* sequence = track->sequence;

    sequence->activeTracks--;
    track->state = SEQ_STOPPED;
    if (sequence->activeTracks == 0) {
        sequence->reachedEnd = 1;
    }
}

/* Jumps over an event that starts with its own length. */
static inline void SkipEvent(SeqTrack* track) {
    u32 length = ReadVariableLength(track);

    track->cursor += length;
}

/* Tempo event: its length, then three bytes with the microseconds per beat. From this follows how many ticks
   pass in one frame of the sequencer (16.16 fixed point). */
static inline void ReadTempo(SeqTrack* track) {
    u32 us;
    u32 high;
    u32 middle;

    ReadVariableLength(track);

    high = *track->cursor << 8;
    track->cursor++;
    middle = (high + *track->cursor) << 8;
    track->cursor++;
    us = middle + *track->cursor;
    track->cursor++;
    track->beatsPerSecond = 1000000.0f / (f32)us;
    track->ticksPerFrame = (u32)(65536.0f * (SAMPLES_PER_FRAME / (OUTPUT_RATE / track->beatsPerSecond / (f32)track->sequence->ticksPerBeat)));
}

/* Events that only matter to the player itself and are not sent to the synthesizer. */
static inline void RunMetaEvent(SeqTrack* track) {
    u8 type = *track->cursor;

    track->cursor++;
    switch (type) {
    case META_END_OF_TRACK:
        EndTrack(track);
        break;
    case META_TEMPO:
        ReadTempo(track);
        break;
    default:
        SkipEvent(track);
        break;
    }
}

/* Plays the next event of a track: notes and controls go to the synthesizer, tempo and track end are handled
   here.
   Not finished: 13 of the 185 instructions differ, the size is right. */
void __HBMSEQRunEvent__FP11HBMSYNSYNTHP12_HBMSEQTRACK(Synth* synth, SeqTrack* track) {
    u8 message[3];
    u8 status;

    /* A data byte here means that the event uses the status of the one before it. */
    if (*track->cursor >= 0x80) {
        track->runningStatus = *track->cursor;
        track->cursor++;
    }

    status = track->runningStatus;
    switch (status) {
    /* Data for special devices is skipped. */
    case MIDI_SYSEX:
    case MIDI_SYSEX_CONTINUED:
        SkipEvent(track);
        break;
    /* Tempo, end of the track and other notes for the player. */
    case MIDI_META:
        RunMetaEvent(track);
        break;
    /* Anything else is a normal message with up to two data bytes. */
    default:
        message[0] = status;
        switch (__HBMSEQMidiEventLength[status - 0x80]) {
        case 0:
            break;
        case 1:
            message[1] = *track->cursor;
            track->cursor++;
            break;
        case 2:
            message[1] = *track->cursor;
            track->cursor++;
            message[2] = *track->cursor;
            track->cursor++;
            break;
        }
        HBMSYNMidiInput(synth, message);
        break;
    }

    /* The data is used up. */
    if (track->cursor >= track->end) {
        EndTrack(track);
    }
}
#endif

/* 801E2B48 size 0x11C likely: MTrk chunks */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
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
#endif
