#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);
void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);

typedef u32 (*BpcWrapFunc)(u32 time, u32 start, u32 end);

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* tick of a key; relative keys give a part of the life time */
#define KEY_TICK(key, ratio, life) ((ratio) == 0 ? (key).time.tick : (u32) ((life) * (key).time.ratio))

extern const BpcWrapFunc lbl_80262588[4];
extern void (*const lbl_80262598[])(f32 *out, f32 *a, u32 timeA, f32 *b, u32 timeB, u32 time);

/* Sets a one-number track with keys to the value for its present age. ticks is not used, because the age alone
 * gives the value. */
void BpcAlphaCurve_UpdateKeys(BpcTrack *self, s32 ticks) {
    const BpcTrackDef *def = self->def;
    u32 ratio;
    u32 interpolation;
    BpcKey *keys;
    s32 life;
    u32 time;
    u32 start;
    u32 end;
    s32 low;
    s32 high;
    u32 wrap;
    s32 middle;
    s32 count;

    /* settings of the track; ratio says that key times are parts of the life time */
    wrap = def->u.keyed.wrap;
    interpolation = def->u.keyed.interpolation;
    ratio = def->u.keyed.ratio;
    keys = def->u.keyed.keys;
    count = def->u.keyed.count;
    life = self->life;
    /* the wrap function decides what happens when the age is past the last key */
    time = lbl_80262588[wrap](self->age, 0, KEY_TICK((keys + count)[-1], ratio, life));
    low = 0;
    high = count - 1;
    /* binary search for the two keys around the time */
    while (low <= high) {
        middle = (low + high) / 2;
        start = KEY_TICK(keys[middle], ratio, life);
        end = KEY_TICK(keys[middle + 1], ratio, life);
        if (start <= time && time <= end) {
            break;
        }
        if (start < time) {
            low = middle + 1;
        }
        if (start >= time) {
            high = middle - 1;
        }
    }
    /* the value between these two keys */
    lbl_80262598[interpolation](&self->value.x, (f32 *) &keys[middle], start, (f32 *) &keys[middle + 1], end, time);
}
