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

extern const BpcWrapFunc lbl_802625A8[4];
extern void (*const lbl_802625B8[])(BpcVec2 *out, BpcVec2 *a, u32 timeA, BpcVec2 *b, u32 timeB, u32 time);

/* Advances a two-number track (texture coordinates) with keys. An absolute track takes the value of the keys; a
 * relative one moves along its direction with the speed from the keys. */
void BpcUvCurve_UpdateKeys(BpcTrack *self, s32 ticks) {
    const BpcTrackDef *def = self->def;
    BpcVec4 out;
    u32 absolute;
    u32 ratio;
    u32 interpolation;
    BpcKey *keys;
    s32 count;
    s32 life;
    u32 time;
    u32 start;
    u32 end;
    s32 low;
    s32 high;
    s32 middle;
    u32 wrap;

    /* settings of the track; ratio says that key times are parts of the life time */
    wrap = def->u.keyed.wrap;
    interpolation = def->u.keyed.interpolation;
    absolute = (def->u.keyed.mode & 0xFF00) != 0;
    ratio = def->u.keyed.ratio;
    keys = def->u.keyed.keys;
    count = def->u.keyed.count;
    life = self->life;
    /* the wrap function decides what happens when the age is past the last key */
    time = lbl_802625A8[wrap](self->age, 0, KEY_TICK((keys + count)[-1], ratio, life));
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
    lbl_802625B8[interpolation]((BpcVec2 *) &out, (BpcVec2 *) &keys[middle], start, (BpcVec2 *) &keys[middle + 1], end, time);
    /* relative: x of the key is the speed for one time unit of 200 ticks */
    if (!absolute) {
        f32 distance = 0.005f * out.x * (u32) ticks;

        out.x = self->velocity.x * distance;
        out.y = self->velocity.y * distance;
        self->value.x += out.x;
        self->value.y += out.y;
    } else {
        self->value.x = out.x;
        self->value.y = out.y;
    }
}
