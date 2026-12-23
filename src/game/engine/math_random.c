/* game/engine/math_random.c  0x80021B74-0x80022140. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void ScreenFilter_ctor(void);

/* 80021B74 size 0x228 proven: MT19937 seeding */
/* Mersenne Twister MT19937 */
#define STATE_SIZE 624

extern u32 g_randomState[STATE_SIZE];
extern u32 *g_randomNext;
extern s32 g_randomLeft;
extern s32 g_randomInitialized;
extern s32 g_randomCallCount;
/* Starts the random number generator (Mersenne Twister, MT19937) with a seed. The same seed always gives the
 * same numbers, which replays need. */
void Random_Seed(u32 seed) {
    s32 i;

    g_randomState[0] = seed;
    /* The standard formula that fills the state table from the seed. */
    for (i = 1; i < STATE_SIZE; i++) {
        g_randomState[i] = 0x6C078965 * (g_randomState[i - 1] ^ (g_randomState[i - 1] >> 30)) + i;
    }
    /* Makes the first Random_Get build a new block of numbers. */
    g_randomLeft = 1;
    g_randomInitialized = 1;
    g_randomCallCount = 0;
    g_randomNext = NULL;
}

/* 80021D9C size 0x318 proven: MT19937 state update */
#pragma push
/* Mersenne Twister MT19937 */
#define STATE_SIZE 624
#define STATE_SHIFT 397
#define MIX_BITS(u, v) (((u) & 0x80000000) | ((v) & 0x7FFFFFFF))
#define TWIST(u, v) ((MIX_BITS(u, v) >> 1) ^ ((v) & 1 ? 0x9908B0DF : 0))

extern u32 g_randomState[STATE_SIZE];
extern u32 *g_randomNext;
extern s32 g_randomLeft;
extern s32 g_randomInitialized;
extern s32 g_randomCallCount;
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
static inline void Seed(u32 seed) {
    s32 i;

    g_randomState[0] = seed;
    for (i = 1; i < STATE_SIZE; i++) {
        g_randomState[i] = 0x6C078965 * (g_randomState[i - 1] ^ (g_randomState[i - 1] >> 30)) + i;
    }
    g_randomLeft = 1;
    g_randomNext = NULL;
    g_randomInitialized = 1;
    g_randomCallCount = 0;
}

/* Builds the next block of random numbers in the state table (MT19937). Random_Get calls it when the block is
 * used up. */
void Random_NextState(void) {
    u32 *p = g_randomState;
    s32 i;

    if (!g_randomInitialized) {
        /* Standard seed when nobody has set one. */
        Seed(5489);
    }
    g_randomLeft = STATE_SIZE;
    g_randomNext = g_randomState;
    /* First part of the table: the partner value lies further ahead. */
    for (i = STATE_SIZE - STATE_SHIFT + 1; --i; p++) {
        *p = p[STATE_SHIFT] ^ TWIST(p[0], p[1]);
    }
    /* Second part: the partner index has wrapped around to the start. */
    for (i = STATE_SHIFT; --i; p++) {
        *p = p[STATE_SHIFT - STATE_SIZE] ^ TWIST(p[0], p[1]);
    }
    *p = p[STATE_SHIFT - STATE_SIZE] ^ TWIST(p[0], g_randomState[0]);
}
#pragma pop

/* 800220B4 size 0x88 proven: MT19937 tempering, absolute value */
#pragma push
#pragma dont_inline off
#pragma always_inline on
/* Mersenne Twister MT19937 */
#define STATE_SIZE 624

extern u32 g_randomState[STATE_SIZE];
extern u32 *g_randomNext;
extern s32 g_randomLeft;
extern s32 g_randomCallCount;
void Random_NextState(void);
/* Returns the next random number as a value that is not negative. It also counts the calls. */
s32 Random_Get(void) {
    u32 value;
    s32 result;

    if (--g_randomLeft == 0) {
        Random_NextState();
    }
    value = *g_randomNext++;
    /* The standard final mixing steps of MT19937. */
    value ^= value >> 11;
    value ^= (value << 7) & 0x9D2C5680;
    value ^= (value << 15) & 0xEFC60000;
    value ^= value >> 18;
    g_randomCallCount++;
    /* Drop the sign. */
    result = value;
    return result < 0 ? -result : result;
}
#pragma pop

/* 8002213C size 0x4 none:  | live: not reached */
void ScreenFilter_ctor(void) {

}
