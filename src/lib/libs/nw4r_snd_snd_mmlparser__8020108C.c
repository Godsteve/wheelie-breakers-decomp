/* lib/libs/nw4r_snd_snd_mmlparser__8020108C.c: ReadArg__Q44nw4r3snd6detail9MmlParserCFPPCUcPQ44nw4r3snd6detail9SeqPlayerPQ44nw4r3snd6detail8SeqTrackQ54nw4r3snd6detail9MmlParser10SeqArgType. Belongs to lib/libs/nw4r_snd_snd_mmlparser.c, kept apart because its declarations differ from its neighbours'. */
/* 8020108C size 0x16C likely: vtable 802A3168, MML command switch */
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

/* Variables 0 to 15 belong to the sequence, 16 to 31 are shared by all sequences, 32 to 47 belong to the track. */
inline volatile s16* GetVariablePtr(SeqPlayer* player, SeqTrack* track, int index) {
    if (index < SeqPlayer::VARIABLE_NUM) {
        return player->GetVariablePtr(index);
    }
    if (index < SeqPlayer::VARIABLE_NUM + SeqTrack::VARIABLE_NUM) {
        return track->GetVariablePtr(index - SeqPlayer::VARIABLE_NUM);
    }
    return NULL;
}

inline s32 ReadVariableLength(const u8** stream) {
    u32 value = 0;
    u8 byte;

    do {
        byte = ReadByte(stream);
        value <<= 7;
        value |= byte & 0x7F;
    } while (byte & 0x80);
    return value;
}

/* Reads one argument of a command and moves the stream on behind it. */
s32 MmlParser::ReadArg(const u8** stream, SeqPlayer* player, SeqTrack* track, SeqArgType type) const {
    s32 value;

    switch (type) {
    case ARG_U8:
        value = ReadByte(stream);
        break;
    case ARG_S16:
        value = Read16(stream);
        break;
    case ARG_VARIABLE_LENGTH:
        value = ReadVariableLength(stream);
        break;
    case ARG_VARIABLE: {
        volatile s16* variable = GetVariablePtr(player, track, ReadByte(stream));

        /* A wrong number leaves the value undefined. */
        if (variable != NULL) {
            value = *variable;
        }
        break;
    }
    case ARG_RANDOM: {
        s16 min = Read16(stream);
        s16 max = Read16(stream);

        s32 random = Util::CalcRandom();

        random *= max - min + 1;
        random >>= 16;      /* the random number has 16 bits */
        random += min;
        value = random;
        break;
    }
    }
    return value;
}

} // namespace detail
} // namespace snd
} // namespace nw4r
