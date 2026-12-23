/* lib/libs/nw4r_snd_snd_mmlparser__802000EC.c: nw4r_snd_MmlParser_Parse. Belongs to lib/libs/nw4r_snd_snd_mmlparser.c, kept apart because its declarations differ from its neighbours'. */
/* 802000EC size 0x6D0 likely: vtable 802A3168, MML command switch */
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

inline u8 ReadByte(const u8** stream) { return *(*stream)++; }

/* Reads a 16-bit number, upper byte first, and moves on behind it. */
inline u16 Read16(const u8** stream) {
    u16 value = ReadByte(stream);
    value <<= 8;
    value |= ReadByte(stream);
    return value;
}

/* The same for a 24-bit number. */
inline u32 Read24(const u8** stream) {
    u32 value = ReadByte(stream);
    value <<= 8;
    value |= ReadByte(stream);
    value <<= 8;
    value |= ReadByte(stream);
    return value;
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

#define KEY_MAX 127

} // namespace detail
} // namespace snd
} // namespace nw4r

/* Reads one note or command of a track and carries it out. */
extern "C" ParseResult nw4r_snd_MmlParser_Parse(const MmlParser* self, MmlSeqTrack* track, bool doNoteOn) {
    SeqTrack::ParserTrackParam& param = track->GetParserTrackParam();
    SeqPlayer* player = track->GetSeqPlayer();
    MmlParser::SeqArgType argType;
    MmlParser::SeqArgType timeArgType = MmlParser::ARG_NONE;
    bool useArgType = false;
    bool doExecute = true;
    u32 command = ReadByte(&param.currentAddr);

    /* Up to three prefixes can stand in front of the command. */
    if (command == CMD_ONLY_IF) {
        command = ReadByte(&param.currentAddr);
        doExecute = param.cmpFlag != false;
    }

    if (command == MML_TIME_S16) {
        command = ReadByte(&param.currentAddr);
        timeArgType = MmlParser::ARG_S16;
    } else if (command == CMD_TIME_RANDOM) {
        command = ReadByte(&param.currentAddr);
        timeArgType = MmlParser::ARG_RANDOM;
    } else if (command == CMD_TIME_FROM_VARIABLE) {
        command = ReadByte(&param.currentAddr);
        timeArgType = MmlParser::ARG_VARIABLE;
    }

    if (command == MML_RANDOM_ARG) {
        command = ReadByte(&param.currentAddr);
        argType = MmlParser::ARG_RANDOM;
        useArgType = true;
    } else if (command == MML_VARIABLE_ARG) {
        command = ReadByte(&param.currentAddr);
        argType = MmlParser::ARG_VARIABLE;
        useArgType = true;
    }

    if ((command & 0x80) == 0) {
        /* A note: key, velocity and length. */
        u8 velocity;
        s32 length;
        int key;

        velocity = ReadByte(&param.currentAddr);
        length = self->ReadArg(&param.currentAddr, player, track, useArgType ? argType : MmlParser::ARG_VARIABLE_LENGTH);
        key = command + param.transpose;

        if (!doExecute) {
            return PARSE_RESULT_CONTINUE;
        }
        key = ut::Clamp(key, 0, KEY_MAX);

        if (!param.muteFlag && doNoteOn) {
            /* Length 0 means a note without end. */
            self->NoteOnCommandProc(track, key, velocity, length > 0 ? length : -1, param.tieFlag);
        }
        if (param.noteWaitFlag) {
            param.wait = length;
            if (length == 0) {
                param.noteFinishWait = true;
            }
        }
    } else {
        s32 firstArg = 0;
        s32 secondArg = 0;

        /* The upper half of the command byte tells which arguments follow. */
        switch (MML_GROUP(command)) {
        case 0x80:
            switch (command) {
            case MML_WAIT: {
                s32 time = self->ReadArg(&param.currentAddr, player, track, useArgType ? argType : MmlParser::ARG_VARIABLE_LENGTH);
                if (doExecute) {
                    param.wait = time;
                }
                break;
            }
            case MML_SET_PROGRAM:
                firstArg = self->ReadArg(&param.currentAddr, player, track, useArgType ? argType : MmlParser::ARG_VARIABLE_LENGTH);
                if (doExecute) {
                    self->CommandProc(track, command, firstArg, secondArg);
                }
                break;
            case CMD_START_TRACK: {
                u8 trackNo = ReadByte(&param.currentAddr);
                u32 offset = Read24(&param.currentAddr);
                if (doExecute) {
                    firstArg = trackNo;
                    secondArg = offset;
                    self->CommandProc(track, command, firstArg, secondArg);
                }
                break;
            }
            case MML_JUMP: {
                u32 offset = Read24(&param.currentAddr);
                if (doExecute) {
                    firstArg = offset;
                    self->CommandProc(track, command, firstArg, secondArg);
                }
                break;
            }
            case MML_CALL: {
                u32 offset = Read24(&param.currentAddr);
                if (doExecute) {
                    firstArg = offset;
                    self->CommandProc(track, command, firstArg, secondArg);
                }
                break;
            }
            }
            break;

        case 0xB0:
        case 0xC0:
        case 0xD0: {
            u8 value = self->ReadArg(&param.currentAddr, player, track, useArgType ? argType : MmlParser::ARG_U8);

            /* Volume and pan can move to the new value over some time. */
            if (timeArgType != MmlParser::ARG_NONE) {
                secondArg = self->ReadArg(&param.currentAddr, player, track, timeArgType);
            }
            if (!doExecute) {
                break;
            }

            switch (command) {
            case MML_SET_TRANSPOSE:
            case MML_SET_PITCH_BEND:
                firstArg = *reinterpret_cast<s8*>(&value);
                break;
            default:
                firstArg = static_cast<u8>(value);
                break;
            }
            self->CommandProc(track, command, firstArg, secondArg);
            break;
        }

        case 0x90:
            if (doExecute) {
                self->CommandProc(track, command, firstArg, secondArg);
            }
            break;

        case 0xA0:      /* the prefixes; they have been read already */
            break;

        case 0xE0:
            firstArg = static_cast<s16>(self->ReadArg(&param.currentAddr, player, track, useArgType ? argType : MmlParser::ARG_S16));
            if (doExecute) {
                self->CommandProc(track, command, firstArg, secondArg);
            }
            break;

        case 0xF0:
            switch (command) {
            case CMD_RESERVE_TRACKS:
                /* Only counts at the start of a sequence, so skip its argument here. */
                Read16(&param.currentAddr);
                break;
            case MML_END:
                if (doExecute) {
                    return PARSE_RESULT_FINISH;
                }
                break;
            case MML_EXTENDED: {
                u32 extended = ReadByte(&param.currentAddr);

                switch (MML_GROUP(extended)) {
                case 0xE0:
                    firstArg = static_cast<u16>(self->ReadArg(&param.currentAddr, player, track, useArgType ? argType : MmlParser::ARG_S16));
                    if (doExecute) {
                        self->CommandProc(track, (command << 8) + extended, firstArg, secondArg);
                    }
                    break;
                case 0x80:
                case 0x90:
                    firstArg = ReadByte(&param.currentAddr);
                    secondArg = static_cast<s16>(self->ReadArg(&param.currentAddr, player, track, useArgType ? argType : MmlParser::ARG_S16));
                    if (doExecute) {
                        self->CommandProc(track, (command << 8) + extended, firstArg, secondArg);
                    }
                    break;
                }
                /* goes on: the plain command is sent as well, and nothing listens to it */
            }
            default:
                if (doExecute) {
                    self->CommandProc(track, command, firstArg, secondArg);
                }
                break;
            }
            break;
        }
    }
    return PARSE_RESULT_CONTINUE;
}
