/* lib/libs/nw4r_snd_snd_mmlparser__802007BC.c: nw4r_snd_MmlParser_CommandProc. Belongs to lib/libs/nw4r_snd_snd_mmlparser.c, kept apart because its declarations differ from its neighbours'. */
/* 802007BC size 0x8B8 likely: vtable 802A3168, MML command switch */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
/* The shared header only knows a part of these two classes. */
#define MmlParser MmlParserOutside
#define Util UtilOutside
#include "wb/lib_r4g.h"
#undef MmlParser
#undef Util

using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

namespace nw4r {
namespace snd {
namespace detail {

class Util {
public:
    static u16 CalcRandom();
};

/* Reads the command stream of a sequence. A byte below 0x80 is a note, any other
   byte a command. */
class MmlParser {
public:
    /* How the last argument of a command is stored. */
    enum SeqArgType {
        ARG_NONE,
        ARG_U8,
        ARG_S16,
        ARG_VARIABLE_LENGTH,        /* 7 bits per byte, the top bit says that more follow */
        ARG_RANDOM,                 /* two limits, the value lies somewhere between */
        ARG_VARIABLE                /* number of a variable that holds the value */
    };

    virtual void CommandProc(MmlSeqTrack* track, u32 command, s32 firstArg, s32 secondArg) const;                          // 0x8
    virtual Channel* NoteOnCommandProc(MmlSeqTrack* track, int key, int velocity, s32 length, bool tie) const;    // 0xC
    s32 ReadArg(const u8** stream, SeqPlayer* player, SeqTrack* track, SeqArgType type) const;
};

/* Variables 0 to 15 belong to the sequence, 16 to 31 are shared by all sequences, 32 to 47 belong to the track. */
inline volatile s16* GetVariablePtr(SeqPlayer* player, SeqTrack* track, int index) {
    if (index < SeqPlayer::VARIABLE_NUM) {
        return player->GetVariablePtr(index);
    }
    return index < SeqPlayer::VARIABLE_NUM + SeqTrack::VARIABLE_NUM ? track->GetVariablePtr(index - SeqPlayer::VARIABLE_NUM) : NULL;
}

enum MmlCommand {
    MML_WAIT               = 0x80,
    MML_SET_PROGRAM        = 0x81,
    CMD_START_TRACK         = 0x88,
    MML_JUMP               = 0x89,
    MML_CALL               = 0x8A,

    /* These stand in front of another command and change how it is read. */
    MML_RANDOM_ARG         = 0xA0,
    MML_VARIABLE_ARG       = 0xA1,
    CMD_ONLY_IF                 = 0xA2,
    MML_TIME_S16           = 0xA3,
    CMD_TIME_RANDOM        = 0xA4,
    CMD_TIME_FROM_VARIABLE      = 0xA5,

    MML_SET_TIMEBASE       = 0xB0,
    MML_SET_HOLD           = 0xB1,
    MML_SET_ONE_NOTE       = 0xB2,
    MML_SET_VELOCITY_RANGE = 0xB3,
    MML_SET_PAN            = 0xC0,
    MML_SET_VOLUME         = 0xC1,
    MML_SET_PLAYER_VOLUME  = 0xC2,
    MML_SET_TRANSPOSE      = 0xC3,
    MML_SET_PITCH_BEND     = 0xC4,
    MML_SET_BEND_RANGE     = 0xC5,
    MML_SET_PRIORITY       = 0xC6,
    MML_SET_NOTE_WAIT      = 0xC7,
    MML_SET_TIE            = 0xC8,
    MML_SET_PORTAMENTO_KEY = 0xC9,
    MML_SET_LFO_DEPTH      = 0xCA,
    MML_SET_LFO_SPEED      = 0xCB,
    MML_SET_LFO_TARGET     = 0xCC,
    MML_SET_LFO_RANGE      = 0xCD,
    MML_SET_PORTAMENTO     = 0xCE,
    MML_SET_PORTAMENTO_TIME = 0xCF,
    MML_SET_ATTACK         = 0xD0,
    MML_SET_DECAY          = 0xD1,
    MML_SET_SUSTAIN        = 0xD2,
    MML_SET_RELEASE        = 0xD3,
    MML_LOOP_START         = 0xD4,
    MML_SET_VOLUME2        = 0xD5,
    MML_PRINT_VARIABLE     = 0xD6,
    MML_SET_SURROUND_PAN   = 0xD7,
    MML_SET_LPF_FREQ       = 0xD8,
    MML_SET_FX_SEND_A      = 0xD9,
    MML_SET_FX_SEND_B      = 0xDA,
    MML_SET_MAIN_SEND      = 0xDB,
    MML_SET_INIT_PAN       = 0xDC,
    MML_SET_MUTE           = 0xDD,
    MML_SET_FX_SEND_C      = 0xDE,
    MML_SET_DAMPER         = 0xDF,
    MML_SET_LFO_DELAY      = 0xE0,
    MML_SET_TEMPO          = 0xE1,
    MML_SET_SWEEP_PITCH    = 0xE3,
    MML_EXTENDED           = 0xF0,      /* a second command byte follows */
    MML_LOOP_END           = 0xFC,
    MML_RETURN             = 0xFD,
    CMD_RESERVE_TRACKS        = 0xFE,
    MML_END                = 0xFF
};

/* Second byte after MML_EXTENDED */
enum MmlExtendedCommand {
    MML_VAR_SET            = 0x80,
    MML_VAR_ADD            = 0x81,
    MML_VAR_SUBTRACT       = 0x82,
    MML_VAR_MULTIPLY       = 0x83,
    MML_VAR_DIVIDE         = 0x84,
    MML_VAR_SHIFT          = 0x85,
    MML_VAR_RANDOM         = 0x86,
    MML_VAR_AND            = 0x87,
    MML_VAR_OR             = 0x88,
    MML_VAR_XOR            = 0x89,
    MML_VAR_NOT            = 0x8A,
    MML_VAR_MODULO         = 0x8B,
    MML_IF_EQUAL           = 0x90,
    MML_IF_GREATER_EQUAL   = 0x91,
    MML_IF_GREATER         = 0x92,
    MML_IF_LESS_EQUAL      = 0x93,
    MML_IF_LESS            = 0x94,
    MML_IF_NOT_EQUAL       = 0x95,
    MML_USER_PROC          = 0xE0
};

#define MML_GROUP(command) ((command) & 0xF0)

#define TEMPO_MAX        1023
#define PROGRAM_COUNT    0x10000
#define CALL_DEPTH_MAX   3
#define PAN_CENTER       64
#define DAMPER_ON        64

/* What the sequence comes back to after a call, or at the end of a loop. */
struct CallStackEntry {
    bool isLoop;
    u8 loopCount;               /* 0 = without end */
    const u8* address;
};

inline CallStackEntry* GetCallStack(SeqTrack::ParserTrackParam& param) { return reinterpret_cast<CallStackEntry*>(param.callStack); }

} // namespace detail
} // namespace snd
} // namespace nw4r

extern "C" void OSReport(const char* format, ...);
extern "C" bool lbl_803B2898;   /* set when MML_PRINT_VARIABLE may write to the console */

/* Carries out one command of a sequence. Extended commands have MML_EXTENDED in
   the second byte. Unknown commands are ignored. */
extern "C" void nw4r_snd_MmlParser_CommandProc(const MmlParser* self, MmlSeqTrack* track, u32 command, s32 firstArg, s32 secondArg) {
    SeqTrack::ParserTrackParam& param = track->GetParserTrackParam();
    SeqPlayer* player = track->GetSeqPlayer();
    SeqPlayer::ParserPlayerParam& playerParam = player->GetParserPlayerParam();

    if (command <= 0xFF) {
        switch (command) {
        /* settings of the whole sequence and of the track */
        case MML_SET_TEMPO:
            playerParam.tempo = ut::Clamp<int>(firstArg, 0, TEMPO_MAX);
            break;
        case MML_SET_TIMEBASE:
            playerParam.timebase = firstArg;
            break;
        case MML_SET_PROGRAM:
            if (firstArg < PROGRAM_COUNT) {
                param.prgNo = static_cast<u16>(firstArg);
            }
            break;
        case MML_SET_MUTE:
            track->SetMute(static_cast<SeqMute>(firstArg));
            break;
        case MML_SET_VOLUME:
            param.volume.SetTarget(firstArg, secondArg);
            break;
        case MML_SET_VOLUME2:
            param.volume2 = firstArg;
            break;
        case MML_SET_VELOCITY_RANGE:
            param.velocityRange = firstArg;
            break;
        case MML_SET_PLAYER_VOLUME:
            playerParam.volume = firstArg;
            break;
        case MML_SET_TRANSPOSE:
            param.transpose = firstArg;
            break;
        case MML_SET_PITCH_BEND:
            param.pitchBend = firstArg;
            break;
        case MML_SET_BEND_RANGE:
            param.bendRange = firstArg;
            break;
        case MML_SET_PAN:
            param.pan.SetTarget(firstArg - PAN_CENTER, secondArg);
            break;
        case MML_SET_INIT_PAN:
            param.initPan = firstArg - PAN_CENTER;
            break;
        case MML_SET_SURROUND_PAN:
            param.surroundPan.SetTarget(firstArg, secondArg);
            break;
        case MML_SET_PRIORITY:
            param.priority = firstArg;
            break;
        case MML_SET_NOTE_WAIT:
            param.noteWaitFlag = firstArg != 0;
            break;
        case MML_SET_PORTAMENTO_TIME:
            param.portaTime = firstArg;
            break;

        /* the slow oscillation */
        case MML_SET_LFO_DEPTH:
            param.lfoParam.depth = static_cast<u8>(firstArg) / 128.0f;
            break;
        case MML_SET_LFO_SPEED:
            param.lfoParam.speed = 100.0f / 256.0f * static_cast<u8>(firstArg);
            break;
        case MML_SET_LFO_TARGET:
            param.lfoTarget = firstArg;
            break;
        case MML_SET_LFO_RANGE:
            param.lfoParam.range = firstArg;
            break;
        case MML_SET_LFO_DELAY:
            param.lfoParam.delay = firstArg * 5;
            break;
        case MML_SET_SWEEP_PITCH:
            param.sweepPitch = firstArg / 64.0f;
            break;

        /* the course of the volume of a note */
        case MML_SET_ATTACK:
            param.attack = firstArg;
            break;
        case MML_SET_DECAY:
            param.decay = firstArg;
            break;
        case MML_SET_SUSTAIN:
            param.sustain = firstArg;
            break;
        case MML_SET_RELEASE:
            param.release = firstArg;
            break;
        case MML_SET_HOLD:
            param.holdTime = static_cast<u8>(firstArg);
            break;
        case MML_SET_DAMPER:
            param.damperFlag = static_cast<u8>(firstArg) >= DAMPER_ON;
            break;

        /* In both of these modes notes share one channel, so the old notes have to go. */
        case MML_SET_TIE:
            param.tieFlag = firstArg != 0;
            track->ReleaseAllChannel(-1);
            track->FreeAllChannel();
            break;
        case MML_SET_ONE_NOTE:
            param.oneNoteAtATime = firstArg != 0;
            if (param.oneNoteAtATime) {
                track->ReleaseAllChannel(-1);
                track->FreeAllChannel();
            }
            break;

        case MML_SET_PORTAMENTO_KEY:
            param.portaKey = firstArg + param.transpose;
            param.portaFlag = true;
            break;
        case MML_SET_PORTAMENTO:
            param.portaFlag = firstArg != 0;
            break;
        case MML_SET_LPF_FREQ:
            param.lpfFreq = firstArg;
            break;
        case MML_SET_FX_SEND_A:
            param.fxSend[AUX_A] = firstArg;
            break;
        case MML_SET_FX_SEND_B:
            param.fxSend[AUX_B] = firstArg;
            break;
        case MML_SET_FX_SEND_C:
            param.fxSend[AUX_C] = firstArg;
            break;
        case MML_SET_MAIN_SEND:
            param.mainSend = firstArg;
            break;

        case MML_PRINT_VARIABLE:
            if (lbl_803B2898) {
                volatile s16* variable = GetVariablePtr(player, track, firstArg);
                /* The number is counted from the start of its own group of variables. */
                int number = firstArg >= SeqPlayer::VARIABLE_NUM ? firstArg - SeqPlayer::VARIABLE_NUM
                           : firstArg >= SeqPlayer::LOCAL_VARIABLE_NUM ? firstArg - SeqPlayer::LOCAL_VARIABLE_NUM
                           : firstArg;
                const char* group = firstArg >= SeqPlayer::VARIABLE_NUM ? "T"
                                  : firstArg >= SeqPlayer::LOCAL_VARIABLE_NUM ? "G"
                                  : "";

                OSReport("#%08x[%d]: printvar %sVAR_%d(%d) = %d\n", player, track->GetPlayerTrackNo(), group, number, firstArg, *variable);
            }
            break;

        /* the order of the commands */
        case CMD_START_TRACK: {
            SeqTrack* newTrack = player->GetPlayerTrack(firstArg);

            if (newTrack != NULL && newTrack != track) {
                newTrack->Close();
                newTrack->SetSeqData(param.baseAddr, secondArg);
                newTrack->Open();
            }
            break;
        }
        case MML_JUMP:
            param.currentAddr = param.baseAddr + firstArg;
            break;
        case MML_CALL:
            if (param.callStackDepth < CALL_DEPTH_MAX) {
                CallStackEntry* entry = &GetCallStack(param)[param.callStackDepth];

                entry->address = param.currentAddr;
                entry->isLoop = false;
                param.callStackDepth++;
                param.currentAddr = param.baseAddr + firstArg;
            }
            break;
        case MML_RETURN: {
            CallStackEntry* entry = NULL;

            /* Loops that were still open inside the call are dropped. */
            while (param.callStackDepth != 0) {
                param.callStackDepth--;
                if (!GetCallStack(param)[param.callStackDepth].isLoop) {
                    entry = &GetCallStack(param)[param.callStackDepth];
                    break;
                }
            }
            if (entry != NULL) {
                param.currentAddr = entry->address;
            }
            break;
        }
        case MML_LOOP_START:
            if (param.callStackDepth < CALL_DEPTH_MAX) {
                CallStackEntry* entry = &GetCallStack(param)[param.callStackDepth];

                entry->address = param.currentAddr;
                entry->loopCount = firstArg;
                entry->isLoop = true;
                param.callStackDepth++;
            }
            break;
        case MML_LOOP_END:
            if (param.callStackDepth != 0) {
                CallStackEntry* entry = &GetCallStack(param)[param.callStackDepth - 1];
                u8 count;

                if (!entry->isLoop) {
                    break;
                }
                count = entry->loopCount;
                if (count != 0) {
                    count--;
                    if (count == 0) {
                        param.callStackDepth--;
                        break;
                    }
                }
                entry->loopCount = count;
                param.currentAddr = entry->address;
            }
            break;
        }
    } else if (command <= 0xFFFF) {
        u32 extended = command & 0xFF;
        volatile s16* variable = NULL;

        /* Calculations and comparisons work on a variable. */
        if (MML_GROUP(extended) == 0x80 || MML_GROUP(extended) == 0x90) {
            variable = GetVariablePtr(player, track, firstArg);
            if (variable == NULL) {
                return;
            }
        }

        switch (extended) {
        case MML_VAR_SET:
            *variable = secondArg;
            break;
        case MML_VAR_ADD:
            *variable += secondArg;
            break;
        case MML_VAR_SUBTRACT:
            *variable -= secondArg;
            break;
        case MML_VAR_MULTIPLY:
            *variable *= secondArg;
            break;
        case MML_VAR_DIVIDE:
            if (secondArg != 0) {
                *variable /= secondArg;
            }
            break;
        case MML_VAR_SHIFT:
            if (secondArg >= 0) {
                *variable <<= secondArg;
            } else {
                *variable >>= -secondArg;
            }
            break;
        case MML_VAR_RANDOM: {
            bool negative = false;
            s32 random;

            if (secondArg < 0) {
                negative = true;
                secondArg = static_cast<s16>(-secondArg);
            }
            random = Util::CalcRandom();
            random *= secondArg + 1;
            random >>= 16;      /* the random number has 16 bits */
            if (negative) {
                random = -random;
            }
            *variable = random;
            break;
        }
        case MML_VAR_AND:
            *variable &= secondArg;
            break;
        case MML_VAR_OR:
            *variable |= secondArg;
            break;
        case MML_VAR_XOR:
            *variable ^= secondArg;
            break;
        case MML_VAR_NOT:
            *variable = ~static_cast<u16>(secondArg);
            break;
        case MML_VAR_MODULO:
            if (secondArg != 0) {
                *variable %= secondArg;
            }
            break;

        /* The result decides whether a command behind CMD_ONLY_IF is carried out. */
        case MML_IF_EQUAL:
            param.cmpFlag = *variable == secondArg;
            break;
        case MML_IF_GREATER_EQUAL:
            param.cmpFlag = *variable >= secondArg;
            break;
        case MML_IF_GREATER:
            param.cmpFlag = *variable > secondArg;
            break;
        case MML_IF_LESS_EQUAL:
            param.cmpFlag = *variable <= secondArg;
            break;
        case MML_IF_LESS:
            param.cmpFlag = *variable < secondArg;
            break;
        case MML_IF_NOT_EQUAL:
            param.cmpFlag = *variable != secondArg;
            break;

        case MML_USER_PROC:
            player->CallSeqUserprocCallback(static_cast<u16>(firstArg), track);
            break;
        }
    }
}
