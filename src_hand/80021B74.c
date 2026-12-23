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
