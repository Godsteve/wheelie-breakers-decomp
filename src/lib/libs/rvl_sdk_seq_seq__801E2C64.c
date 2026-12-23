/* lib/libs/rvl_sdk_seq_seq__801E2C64.c: __HBMSEQReadHeader__FP15_HBMSEQSEQUENCEPUc. Belongs to lib/libs/rvl_sdk_seq_seq.c, kept apart because its declarations differ from its neighbours'. */
/* 801E2C64 size 0x8C likely: MThd format */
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

/* First block of a MIDI file; the tracks follow behind it. */
typedef struct MidiHeader {
    u32 tag;                    /* 0x00: "MThd" */
    u32 size;                   /* 0x04: size of the fields below, normally 6 */
    u16 format;                 /* 0x08: 0 = one track, 1 = tracks that play together */
    u16 trackCount;             /* 0x0A */
    s16 ticksPerBeat;           /* 0x0C */
} MidiHeader;

void __HBMSEQInitTracks__FP15_HBMSEQSEQUENCEPUci(Sequence* sequence, u8* data, int trackCount);

/* Reads the header of a MIDI file and finds its tracks. */
void __HBMSEQReadHeader__FP15_HBMSEQSEQUENCEPUc(Sequence* sequence, u8* midiFile) {
    MidiHeader* header = (MidiHeader*)midiFile;
    u8* tracks = (u8*)&header->ticksPerBeat + sizeof(header->ticksPerBeat);
    u16 format = header->format;

    /* The header may be longer than the six bytes that are known. */
    tracks = tracks + (header->size - 6);

    sequence->trackCount = header->trackCount;
    sequence->ticksPerBeat = header->ticksPerBeat;

    switch (format) {
    case 0:
        sequence->trackCount = 1;
        __HBMSEQInitTracks__FP15_HBMSEQSEQUENCEPUci(sequence, tracks, 1);
        break;
    case 1:
        __HBMSEQInitTracks__FP15_HBMSEQSEQUENCEPUci(sequence, tracks, sequence->trackCount);
        break;
    }

    sequence->activeTracks = sequence->trackCount;
}
