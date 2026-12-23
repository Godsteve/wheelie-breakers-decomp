/* lib/libs/nw4r_snd_snd_envgenerator__801FE5F4.c: __ct__Q44nw4r3snd6detail12EnvGeneratorFv. Belongs to lib/libs/nw4r_snd_snd_envgenerator.c, kept apart because its declarations differ from its neighbours'. */
/* 801FE5F4 size 0x44 likely: ADSR status machine, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
namespace nw4r {
namespace snd {
namespace detail {

/* Volume envelope of a note: attack, hold, decay, sustain, release.
   The volume is kept in tenths of a decibel. */
class EnvGenerator {
public:
    enum Status { STATUS_ATTACK, PHASE_HOLD, STATUS_DECAY, STATUS_SUSTAIN, STATUS_RELEASE };

    static const volatile f32 VOLUME_INIT;
    static const s16 DecibelSquareTable[128];

    EnvGenerator();
    void Init(f32 decibel);
    void Update(int msec);
    void SetAttack(int attack);

    Status mStatus;     // 0x00
    f32 mValue;         // 0x04
    f32 mDecay;         // 0x08: fall per millisecond
    f32 mRelease;       // 0x0C: fall per millisecond
    f32 mAttack;        // 0x10: factor for each millisecond
    u8 mSustain;        // 0x14: index into DecibelSquareTable
    u16 mHold;          // 0x16: length of the hold phase in milliseconds
    u16 mHoldTimeLeft;   // 0x18
};

/* Attack factor for each attack setting; 127 is immediate. */
extern "C" const f32 lbl_802630E8[128];

#define ATTACK_IMMEDIATE  127
#define SUSTAIN_FULL      127
#define FALL_IMMEDIATE    65535.0f

/* Puts the envelope back to its start at the given volume. */
inline void EnvGenerator::Init(f32 decibel) {
    mAttack = lbl_802630E8[ATTACK_IMMEDIATE];
    mHold = 0;
    mDecay = FALL_IMMEDIATE;
    mSustain = SUSTAIN_FULL;
    mRelease = FALL_IMMEDIATE;
    mValue = decibel * 10.0f;
    mStatus = STATUS_ATTACK;
}

/* A new envelope starts silent. */
EnvGenerator::EnvGenerator() {
    Init(VOLUME_INIT);
}

} // namespace detail
} // namespace snd
} // namespace nw4r
