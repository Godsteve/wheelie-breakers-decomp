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
