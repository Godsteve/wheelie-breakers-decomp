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
