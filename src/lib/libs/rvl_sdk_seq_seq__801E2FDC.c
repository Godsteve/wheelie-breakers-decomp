/* lib/libs/rvl_sdk_seq_seq__801E2FDC.c: HBMSEQSetState. Belongs to lib/libs/rvl_sdk_seq_seq.c, kept apart because its declarations differ from its neighbours'. */
/* 801E2FDC size 0x138 likely: position in the library object order, behaviour and call structure */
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

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void HBMSYNMidiInput(Synth* synth, u8* message);

#define MIDI_CONTROL_CHANGE 0xB0
#define MIDI_ALL_NOTES_OFF  0x7B

/* Sets all tracks back to their first event and lets them run. */
static inline void RewindTracks(Sequence* sequence) {
    int i;
    u8 byte;
    SeqTrack* track;
    s32 enabled;
    u32 value;

    enabled = OSDisableInterrupts();
    track = sequence->tracks;
    for (i = 0; i < sequence->trackCount; i++) {
        track->cursor = track->start;
        track->ticksPerFrame = track->defaultTicksPerFrame;
        byte = *track->cursor;
        value = byte & 0x7F;
        while (byte & 0x80) {
            track->cursor++;
            byte = *track->cursor;
            value = (value << 7) + (byte & 0x7F);
        }
        track->cursor++;
        track->ticksToNextEvent = value << 16;
        track->state = SEQ_PLAYING;
        track++;
    }
    sequence->activeTracks = sequence->trackCount;
    OSRestoreInterrupts(enabled);
}

/* Starts, loops, pauses or stops a sequence. */
void HBMSEQSetState(Sequence* sequence, u32 state) {
    int channel;
    s32 enabled;
    u8 message[3];

    switch (state) {
    case SEQ_PLAYING:
    case SEQ_LOOPING:
        /* Coming from a pause it goes on where it was. */
        if (sequence->state == SEQ_STOPPED) {
            RewindTracks(sequence);
        }
        sequence->reachedEnd = 0;
        break;
    case SEQ_STOPPED:
    case SEQ_PAUSED:
        /* Let go of every note on all 16 channels. */
        for (channel = 0; channel < 16; channel++) {
            enabled = OSDisableInterrupts();
            message[0] = MIDI_CONTROL_CHANGE | channel;
            message[1] = MIDI_ALL_NOTES_OFF;
            message[2] = 0;
            HBMSYNMidiInput(&sequence->synth, message);
            OSRestoreInterrupts(enabled);
        }
        break;
    }
    sequence->state = state;
}
