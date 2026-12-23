/* lib/libs/middleware_particle_bpc_loader.c  0x801B8704-0x801B8BC4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801B8704 size 0x4C0 likely: position in the library object order, behaviour and call structure */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

s32 BpcCurve_AllocKeys(BpcTrackDef *def, u32 count);

#define TEXTURE_KEY_MAX 64

/* the two curves of the texture coordinates */
enum { CORNER_FIRST, CORNER_SECOND, CORNER_COUNT };

/* bytes in the file */
#define HEADER_SIZE 0xC         /* wrap mode, unused word, number of keys */
#define FILE_KEY_SIZE 0x10      /* pattern number, two unused words, duration */

static inline void SetVec4(BpcVec4 *vec, f32 x, f32 y, f32 z, f32 w) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
    vec->w = w;
}

/* Two readers for words of the little-endian file; both swap the bytes of each half and then the halves.
   They give the same result, but the compiler treats them differently. */
static inline u16 SwapHalf(u16 half) {
    return (half >> 8) | ((half << 8) & 0xFF00);
}

static inline s32 ReadMode(u32 word) {
    u16 high = word >> 16;
    u16 low = word;
    u32 swappedLow = SwapHalf(low) | 0xFFFF0000;
    u32 swappedHigh = SwapHalf(high);

    return (swappedLow << 16) | swappedHigh;
}

static inline s32 ReadCount(u32 word) {
    s32 high = (s32) word >> 16;
    u32 swappedLow = (((word >> 8) & 0xFF) | ((word << 8) & 0xFF00)) | 0xFFFF0000;
    u16 swappedHigh = ((high >> 8) & 0xFF) | ((high << 8) & 0xFF00);

    return (swappedLow << 16) | swappedHigh;
}

/* Reads a texture animation: a list of pictures (parts of the texture) and how long each of them is shown.
   The result are two curves with the texture coordinates of two opposite corners; uv points to both.
   Returns the position behind the data that was read, or NULL if the data is not valid.
   Not finished: one temporary value is in register r7 instead of r8. */
u32 *Bpc_LoadKeys(BpcTrackDef *uv, BpcNodeDef *node, BpcLoadState *state, u32 *data) {
    BpcTrackDef *corners[CORNER_COUNT] = { NULL, NULL };
    s32 i;
    s32 time = 0;
    u32 wrapWord;
    s32 wrap;
    s32 count;
    u32 *keys;
    BpcVec4 *end;

    /* a single picture does not need keys, two constant values will do */
    if (ReadCount(data[2]) < 2) {
        s32 pattern;

        uv[CORNER_FIRST].type = BPC_TRACK_CONST;
        uv[CORNER_SECOND].type = BPC_TRACK_CONST;
        pattern = Bpc_ReadF32(*(f32 *) &data[3]);
        if (pattern < 0 || state->patternCount <= pattern) {
            return NULL;
        }
        BPC_VEC4_SET(uv[CORNER_FIRST].value, state->rects[pattern].x, state->rects[pattern].y, 0.0f, 0.0f);
        BPC_VEC4_SET(uv[CORNER_SECOND].value, state->rects[pattern].x + state->rects[pattern].z,
                     state->rects[pattern].y + state->rects[pattern].w, 0.0f, 0.0f);
        return SKIP(data, HEADER_SIZE + FILE_KEY_SIZE);
    }

    /* Several pictures: read the header. */
    wrapWord = data[0];
    wrap = ReadMode(wrapWord);
    count = ReadCount(data[2]);
    if (count >= TEXTURE_KEY_MAX) {
        return NULL;
    }

    /* Prepare both curves. Modes 0 and 1 of the file become 1, all others 2; probably repeat or stop at the end. */
    for (i = 0; i < CORNER_COUNT; i++) {
        corners[i] = &uv[i];
        corners[i]->type = BPC_TRACK_KEYS;
        corners[i]->flags = 0;
        *(u32 *) corners[i]->unk8 = 0;
        corners[i]->flags = 0;
        *(u32 *) corners[i]->unk8 = 0;
        SetVec4(&corners[i]->value, 0.0f, 0.0f, 0.0f, 1.0f);
        SetVec4(&corners[i]->valueRange, 0.0f, 0.0f, 0.0f, 1.0f);
        SetVec4(&corners[i]->velocity, 0.0f, 0.0f, 0.0f, 1.0f);
        SetVec4(&corners[i]->velocityRange, 0.0f, 0.0f, 0.0f, 0.0f);
        switch (wrap) {
        case 0:
        case 1:
            corners[i]->u.keyed.mode = (corners[i]->u.keyed.mode & ~BPC_MODE_WRAP) | 0x1000000;
            break;
        default:
            corners[i]->u.keyed.mode = (corners[i]->u.keyed.mode & ~BPC_MODE_WRAP) | 0x2000000;
            break;
        }
        corners[i]->u.keyed.mode &= ~BPC_MODE_INTERPOLATION;    /* a picture is replaced at once */
        corners[i]->u.keyed.mode |= BPC_MODE_ABSOLUTE;
        corners[i]->u.keyed.mode &= ~BPC_MODE_RATIO;            /* times are ticks */
        if (BpcCurve_AllocKeys(corners[i], count + 1) != 0) {
            return NULL;
        }
    }

    /* One key for each picture: the corners of its part of the texture and the time at which it starts. */
    keys = SKIP(data, HEADER_SIZE);
    for (i = 0; i < count; i++) {
        s32 pattern = Bpc_ReadF32(*(f32 *) &keys[0]);
        f32 duration = Bpc_ReadF32(*(f32 *) &keys[3]);
        BpcVec4 *vec;

        if (pattern < 0 || state->patternCount <= pattern) {
            return NULL;
        }
        vec = &corners[CORNER_FIRST]->u.keyed.keys[i].value.vec;
        BPC_VEC4_SET(*vec, state->rects[pattern].x,
                     state->rects[pattern].y, 0.0f, 0.0f);
        vec = &corners[CORNER_SECOND]->u.keyed.keys[i].value.vec;
        BPC_VEC4_SET(*vec,
                     state->rects[pattern].x + state->rects[pattern].z,
                     state->rects[pattern].y + state->rects[pattern].w, 0.0f, 0.0f);
        corners[CORNER_FIRST]->u.keyed.keys[i].time.tick = time;
        corners[CORNER_SECOND]->u.keyed.keys[i].time.tick = time;
        time += (s32)duration * lbl_803B1D90;
        keys = SKIP(keys, FILE_KEY_SIZE);
    }

    /* one more key ends the last picture; it repeats the values of the key before */
    end = &corners[CORNER_FIRST]->u.keyed.keys[count].value.vec;
    end->x = (corners[CORNER_FIRST]->u.keyed.keys + count - 1)->value.vec.x;
    end->y = (corners[CORNER_FIRST]->u.keyed.keys + count - 1)->value.vec.y;
    end->z = (corners[CORNER_FIRST]->u.keyed.keys + count - 1)->value.vec.z;
    end->w = (corners[CORNER_FIRST]->u.keyed.keys + count - 1)->value.vec.w;
    end = &corners[CORNER_SECOND]->u.keyed.keys[count].value.vec;
    end->x = (corners[CORNER_SECOND]->u.keyed.keys + count - 1)->value.vec.x;
    end->y = (corners[CORNER_SECOND]->u.keyed.keys + count - 1)->value.vec.y;
    end->z = (corners[CORNER_SECOND]->u.keyed.keys + count - 1)->value.vec.z;
    end->w = (corners[CORNER_SECOND]->u.keyed.keys + count - 1)->value.vec.w;
    corners[CORNER_FIRST]->u.keyed.keys[count].time.tick = time;
    corners[CORNER_SECOND]->u.keyed.keys[count].time.tick = time;
    return keys;
}
#endif
