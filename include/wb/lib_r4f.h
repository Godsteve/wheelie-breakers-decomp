/* Particle effect middleware (bpc_*.c): structures and inline helpers used by several functions.
 * Offsets were checked against all functions of the library. The node, curve and key types replace
 * the older BpcDef, BpcInstance, BpcCurveDef, BpcCurve of libs.h, which have fewer fields. */
#ifndef WB_LIB_R4F_H
#define WB_LIB_R4F_H

#define BPC_OK 0
#define BPC_ERR_BUSY 1        /* pool already set up, or not enough blocks in a row */
#define BPC_ERR_ARGUMENT 7
#define BPC_ERR_SMALL 8       /* work memory too small */
#define BPC_ERR_MEMORY 9      /* pool empty */

#define BPC_FRAME 200         /* ticks of one 60 Hz frame */

typedef struct BpcVec4 { f32 x, y, z, w; } BpcVec4;
typedef struct BpcVec3 { f32 x, y, z; } BpcVec3;
typedef struct BpcVec2 { f32 x, y; } BpcVec2;

typedef f32 BpcMtx34[3][4];
typedef f32 BpcMtx44[4][4];

/* one key; the pool hands out chains of neighbouring blocks */
typedef struct BpcKey { /* size 0x20 */
    /* 0x00 */ union {
        BpcVec4 vec;
        f32 scalar;
        s32 count; /* burst emission: how many to create */
        s32 words[4];
    } value;
    /* 0x10 */ union {
        u32 tick;
        f32 ratio; /* part of the life time */
    } time;
    /* 0x14 */ struct BpcKey *next;
    /* 0x18 */ u8 unk18[8];
} BpcKey;

enum { BPC_TRACK_CONST, BPC_TRACK_MOTION, BPC_TRACK_KEYS };

/* description of one animated value */
typedef struct BpcTrackDef { /* size 0x80 */
    /* 0x00 */ u32 type;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u8 unk8[8];
    /* 0x10 */ BpcVec4 value;
    /* 0x20 */ BpcVec4 valueRange;
    /* 0x30 */ BpcVec4 velocity; /* with keys: direction of a relative track */
    /* 0x40 */ BpcVec4 velocityRange;
    /* 0x50 */ union {
        struct {
            /* 0x50 */ BpcVec4 acceleration;
            /* 0x60 */ BpcVec4 accelerationRange;
            /* 0x70 */ BpcVec4 jerk;
        } motion;
        struct {
            /* 0x50 */ union {
                struct {
                    u32 wrap : 8;
                    u32 interpolation : 8;
                    u32 absolute : 8;
                    u32 ratio : 8; /* key times are parts of the life time */
                };
                u32 mode;
            };
            /* 0x54 */ u8 unk54[8];
            /* 0x5C */ s32 count;
            /* 0x60 */ BpcKey *keys;
            /* 0x64 */ u8 unk64[0x1C];
        } keyed;
    } u;
} BpcTrackDef;

/* parts of BpcTrackDef.u.keyed.mode */
#define BPC_MODE_WRAP 0xFF000000
#define BPC_MODE_INTERPOLATION 0x00FF0000
#define BPC_MODE_ABSOLUTE 0x0000FF00
#define BPC_MODE_RATIO 0x000000FF

/* running animated value */
typedef struct BpcTrack { /* size 0x60 */
    /* 0x00 */ u32 type;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u8 unk8[8];
    /* 0x10 */ BpcVec4 velocity;
    /* 0x20 */ BpcVec4 acceleration;
    /* 0x30 */ u8 unk30[0x10];
    /* 0x40 */ BpcVec4 value;
    /* 0x50 */ const BpcTrackDef *def;
    /* 0x54 */ s32 life;
    /* 0x58 */ u32 age;
    /* 0x5C */ u8 unk5C[4];
} BpcTrack;

/* when and how many children a group creates */
typedef struct BpcEmission { /* size 0x4C, at 0x20 of a definition */
    /* 0x00 */ u32 type; /* 0 cycles, 1 burst */
    /* 0x04 */ u8 unk4[0xC];
    /* 0x10 */ s32 mode;
    /* 0x14 */ s32 hasDelay;
    /* 0x18 */ s32 delay;
    /* 0x1C */ s32 delayRange; /* burst: number of keys */
    /* 0x20 */ BpcKey *keys;
    /* 0x24 */ u8 unk24[0x1C];
    /* 0x40 */ s32 cycles; /* -1 without end */
    /* 0x44 */ s32 count; /* created in one cycle */
    /* 0x48 */ s32 period; /* ticks of one cycle */
} BpcEmission;

enum { BPC_NODE_GROUP, BPC_NODE_PARTICLE };

/* flags of a definition */
#define BPC_DEF_BILLBOARD 0x1
#define BPC_DEF_BILLBOARD_AXIS 0x2
#define BPC_DEF_UNIFORM_SCALE 0x8
#define BPC_DEF_GRAVITY 0x10
#define BPC_DEF_TEXTURE 0x20
#define BPC_DEF_ALPHA 0x40
#define BPC_DEF_LIFE 0x100
#define BPC_DEF_FOLLOW_TRANSLATION 0x200
#define BPC_DEF_FOLLOW_PARENT 0x400
#define BPC_DEF_PARENT_ROLL 0x800
#define BPC_DEF_BIRTH_ROTATION 0x1000
#define BPC_DEF_INHERIT_MASK 0x1600
#define BPC_DEF_PARENT_LIFE 0x2000
#define BPC_DEF_NO_SORT 0x20000
#define BPC_DEF_SORT_DEPTH 0x40000
#define BPC_DEF_LIGHT 0x80000
#define BPC_DEF_LIGHT_TWO_SIDED 0x100000
#define BPC_DEF_ONE_COLOUR 0x200000

/* node of an effect file */
typedef struct BpcNodeDef { /* size 0x7E0 */
    /* 0x000 */ u32 type;
    /* 0x004 */ u32 flags;
    /* 0x008 */ u8 unk8[8];
    /* 0x010 */ struct BpcNodeDef *parent;
    /* 0x014 */ struct BpcNodeDef *next;
    /* 0x018 */ struct BpcNodeDef *child;
    /* 0x01C */ u8 unk1C[4];
    /* 0x020 */ BpcEmission emission;
    /* 0x06C */ u8 unk6C[0x14];
    /* 0x080 */ BpcTrackDef position;
    /* 0x100 */ BpcTrackDef rotation; /* degrees */
    /* 0x180 */ BpcTrackDef scale;
    /* 0x200 */ BpcVec4 gravity;
    /* 0x210 */ s32 life;
    /* 0x214 */ s32 lifeRange;
    /* 0x218 */ u8 unk218[8];
    /* the rest is used by particles only */
    /* 0x220 */ BpcTrackDef alpha;
    /* 0x2A0 */ u32 texture;
    /* 0x2A4 */ u32 priority; /* drawing order */
    /* 0x2A8 */ u32 blendSource;
    /* 0x2AC */ u32 blendDest;
    /* 0x2B0 */ u8 unk2B0[0x10];
    /* 0x2C0 */ BpcTrackDef corners[4];
    /* 0x4C0 */ BpcTrackDef colours[4];
    /* 0x6C0 */ BpcTrackDef uv[2]; /* two opposite corners */
    /* 0x7C0 */ struct BpcNodeDef *nextFree;
    /* 0x7C4 */ u8 unk7C4[0x1C];
} BpcNodeDef;

/* flags of a running emitter or node */
#define BPC_FINISHED 0x4000
#define BPC_STOP_EMISSION 0x8000
#define BPC_LOOP 0x10000

typedef struct BpcGenerator { /* size 0x40, "BpcEmitter" */
    /* 0x00 */ u32 type;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u8 unk8[8];
    /* 0x10 */ s32 cyclesLeft;
    /* 0x14 */ s32 emitted; /* burst: index of the next key, -1 before the start */
    /* 0x18 */ s32 delay;
    /* 0x1C */ u8 unk1C[4];
    /* 0x20 */ const BpcNodeDef *def; /* what it creates */
    /* 0x24 */ u8 unk24[4];
    /* 0x28 */ s32 timer;
    /* 0x2C */ struct BpcGenerator *next;
    /* 0x30 */ u8 unk30[0x10];
} BpcGenerator;

typedef struct BpcColour { u8 r, g, b, a; } BpcColour;

typedef struct BpcQuadVertex { /* size 0x24 */
    /* 0x00 */ BpcVec3 position;
    /* 0x0C */ BpcVec3 normal;
    /* 0x18 */ BpcColour colour;
    /* 0x1C */ BpcVec2 uv;
} BpcQuadVertex;

#define BPC_DRAW_MAX 236

/* running node; effects and groups use u.group, particles u.particle */
typedef struct BpcNode { /* size 0x700 */
    /* 0x000 */ u32 type;
    /* 0x004 */ u32 flags;
    /* 0x008 */ u8 unk8[8];
    /* 0x010 */ struct BpcNode *parent;
    /* 0x014 */ struct BpcNode *next;
    /* 0x018 */ struct BpcNode *child;
    /* 0x01C */ u8 unk1C[4];
    /* 0x020 */ BpcMtx44 birthMtx; /* of the parent, when the node was created */
    /* 0x060 */ BpcMtx44 worldMtx;
    /* 0x0A0 */ BpcTrack position;
    /* 0x100 */ BpcTrack rotation;
    /* 0x160 */ BpcTrack scale;
    /* 0x1C0 */ BpcVec3 fallSpeed;
    /* 0x1CC */ u8 unk1CC[4];
    /* 0x1D0 */ BpcVec3 fall; /* added to the translation of worldMtx */
    /* 0x1DC */ u8 unk1DC[4];
    /* 0x1E0 */ const BpcNodeDef *def;
    /* 0x1E4 */ s32 life;
    /* 0x1E8 */ s32 age;
    /* 0x1EC */ BpcVec3 parentScale;
    /* 0x1F8 */ u8 unk1F8[8];
    /* 0x200 */ union {
        struct {
            /* 0x200 */ BpcGenerator *generators;
            /* 0x204 */ u8 unk204[0x1C];
            /* 0x220 */ BpcVec4 drawScale;
            /* 0x230 */ u32 drawCount;
            /* 0x234 */ u8 unk234[0xC];
            /* 0x240 */ struct BpcNode *drawList[BPC_DRAW_MAX]; /* particles of this frame */
            /* 0x5F0 */ u8 unk5F0[0xF0];
        } group;
        struct {
            /* 0x200 */ u8 unk200[8];
            /* 0x208 */ s32 vertexSize;
            /* 0x20C */ f32 depth; /* squared distance to the camera, for sorting */
            /* 0x210 */ u8 unk210[0x10];
            /* 0x220 */ BpcTrack alpha;
            /* 0x280 */ BpcTrack corners[4];
            /* 0x400 */ BpcTrack colours[4];
            /* 0x580 */ BpcTrack uv[2];
            /* 0x640 */ BpcQuadVertex vertices[4];
            /* 0x6D0 */ u8 unk6D0[0x10];
        } particle;
    } u;
    /* 0x6E0 */ struct BpcNode *nextFree;
    /* 0x6E4 */ u8 unk6E4[0x1C];
} BpcNode;

typedef struct BpcTexture { /* size 0x60 */
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ s32 references;
    /* 0x0C */ u8 unkC[0x24];
    /* 0x30 */ struct _TPLPalette *palette;
    /* 0x34 */ struct _GXTexObj *texObj;
    /* 0x38 */ u32 index; /* of the image in the palette */
    /* 0x3C */ s32 texMap;
    /* 0x40 */ s32 tevStage;
    /* 0x44 */ s32 texCoord;
    /* 0x48 */ u8 unk48[4];
    /* 0x4C */ struct BpcTexture *next;
    /* 0x50 */ u8 unk50[0x10];
} BpcTexture;

typedef struct BpcViewSlot { /* size 0x80 */
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ BpcMtx44 viewMtx;
    /* 0x50 */ u8 unk50[4];
    /* 0x54 */ s32 vertexFormat;
    /* 0x58 */ s32 matrixId;
    /* 0x5C */ u8 unk5C[4];
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 unk61;
    /* 0x62 */ u8 unk62;
    /* 0x63 */ u8 unk63;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ u8 unk68[4];
    /* 0x6C */ BpcTexture *freeTextures;
    /* 0x70 */ BpcTexture *usedTextures;
    /* 0x74 */ u8 unk74[0xC];
} BpcViewSlot;

typedef struct BpcDevice {
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ BpcViewSlot *slots;
    /* 0x14 */ u32 slotCount;
} BpcDevice;

/* base plus or minus half of the range; a macro in the original, the fields are read again after the call */
#define BPC_RANDOM(base, range) \
    (0.0f == (range) ? (base) : (base) + ((range) * (rand() / 32767.0f) - 0.5f * (range)))

/* base plus up to the range, in ticks */
#define BPC_RANDOM_TICKS(base, range) ((range) != 0 ? (base) + (s32) ((range) * (rand() / 32767.0f)) : (base))

#ifdef WB_BPC_LOADER
/* The file is little-endian and read as a stream of words; distances are in bytes.
 * Signed words and floats use one swap, unsigned words another. */
#define SKIP(p, bytes) ((u32 *) ((u8 *) (p) + (bytes)))

static inline u32 Bpc_SwapHalf(u16 value) {
    return (value >> 8) | ((value << 8) & 0xFF00);
}

static inline u32 Bpc_SwapSigned(s32 value) {
    return ((Bpc_SwapHalf(value) | 0xFFFF0000) << 16) | Bpc_SwapHalf(value >> 16);
}

static inline u32 Bpc_SwapUnsigned(u32 value) {
    s32 high = value >> 16;
    u32 low = (((value >> 8) & 0xFF) | ((value << 8) & 0xFF00)) | 0xFFFF0000;

    return (((high >> 8) & 0xFF) | ((high << 8) & 0xFF00)) | (low << 16);
}

static inline s32 Bpc_ReadS32(u32 *data) {
    return Bpc_SwapSigned(*data);
}

static inline u32 Bpc_ReadU32(u32 *data) {
    return Bpc_SwapUnsigned(*data);
}

static inline f32 Bpc_ReadF32(f32 value) {
    u32 word = Bpc_SwapSigned(*(s32 *) &value);

    return *(f32 *) &word;
}

static inline void Bpc_StoreF32(f32 *out, f32 value) {
    u32 word = *(u32 *) &value;

    *(u32 *) out = Bpc_SwapSigned(word);
}

/* reads a float into a variable; the temporaries belong to the block */
#define BPC_READ_F32(out, in)                       \
    {                                               \
        f32 raw = *(f32 *) &(in);                   \
        u32 word = Bpc_SwapSigned(*(s32 *) &raw);   \
                                                    \
        (out) = *(f32 *) &word;                     \
    }

#define BPC_PATTERN_MAX 64

/* what the loader keeps while it reads one file */
typedef struct BpcLoadState { /* size 0x510 */
    /* 0x000 */ u32 version;
    /* 0x004 */ s32 patternCount;
    /* 0x008 */ u8 unk8[8];
    /* 0x010 */ u32 textures[BPC_PATTERN_MAX];
    /* 0x110 */ BpcVec4 rects[BPC_PATTERN_MAX];
} BpcLoadState;

#define BPC_VEC4_SET(v, a, b, c, d) \
    ((v).x = (a), (v).y = (b), (v).z = (c), (v).w = (d))

extern s32 lbl_803B1D90; /* ticks of one time unit */
#endif

#endif
