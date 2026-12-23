/* lib/libs/rvl_sdk_seq_seq__801E2EB4.c: HBMSEQAddSequence. Belongs to lib/libs/rvl_sdk_seq_seq.c, kept apart because its declarations differ from its neighbours'. */
/* 801E2EB4 size 0x90 likely: position in the library object order, behaviour and call structure */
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

extern Sequence* __SEQSequenceList;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void HBMSYNInitSynth(Synth* synth, void* wavetable, void* pcm, void* adpcm);
void __HBMSEQReadHeader__FP15_HBMSEQSEQUENCEPUc(Sequence* sequence, u8* midiFile);

/* Puts a sequence at the front of the list. The sound interrupt walks the
   same list, so interrupts stay off while the links change. */
static inline void LinkSequence(Sequence* sequence) {
    s32 enabled = OSDisableInterrupts();

    if (__SEQSequenceList != NULL) {
        sequence->next = __SEQSequenceList;
    } else {
        sequence->next = NULL;
    }
    __SEQSequenceList = sequence;
    OSRestoreInterrupts(enabled);
}

/* Prepares a MIDI file for playback with the given instrument bank and
   registers it with the sequencer. It stays stopped until its state is set. */
void HBMSEQAddSequence(Sequence* sequence, u8* midiFile, void* wavetable, void* pcm, void* adpcm) {
    HBMSYNInitSynth(&sequence->synth, wavetable, pcm, adpcm);
    sequence->state = SEQ_STOPPED;
    __HBMSEQReadHeader__FP15_HBMSEQSEQUENCEPUc(sequence, midiFile);
    LinkSequence(sequence);
}
