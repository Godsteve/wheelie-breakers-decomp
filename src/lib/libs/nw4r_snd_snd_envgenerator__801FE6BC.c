/* lib/libs/nw4r_snd_snd_envgenerator__801FE6BC.c: Update__Q44nw4r3snd6detail12EnvGeneratorFi. Belongs to lib/libs/nw4r_snd_snd_envgenerator.c, kept apart because its declarations differ from its neighbours'. */
/* 801FE6BC size 0x15C likely: ADSR status machine, object order */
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

/* Moves the envelope forward by some milliseconds. */
void EnvGenerator::Update(int msec) {
    switch (mStatus) {
    case STATUS_ATTACK:
        /* The value is negative and is pulled towards zero, which is full volume. */
        while (msec > 0) {
            mValue *= mAttack;
            msec--;
            if (mValue > -(1.0f / 32.0f)) {
                mValue = 0.0f;
                mStatus = PHASE_HOLD;
                mHoldTimeLeft = mHold;
                return;
            }
        }
        break;

    case PHASE_HOLD:
        if (msec < mHoldTimeLeft) {
            mHoldTimeLeft -= msec;
        } else {
            /* The time that is left over already belongs to the decay phase. */
            msec -= mHoldTimeLeft;
            mHoldTimeLeft = 0;
            mStatus = STATUS_DECAY;
        }
        if (mStatus != STATUS_DECAY) {
            break;
        }
        /* fall through */

    case STATUS_DECAY: {
        f32 sustain = DecibelSquareTable[mSustain];

        mValue -= mDecay * msec;
        if (mValue < sustain) {
            mValue = sustain;
            mStatus = STATUS_SUSTAIN;
        }
        break;
    }

    case STATUS_SUSTAIN:
        break;

    case STATUS_RELEASE:
        mValue -= mRelease * msec;
        break;
    }
}

} // namespace detail
} // namespace snd
} // namespace nw4r
