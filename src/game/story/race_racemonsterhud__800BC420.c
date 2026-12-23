/* game/story/race_racemonsterhud__800BC420.c: RaceMonsterHud_SetNumber. Belongs to game/story/race_racemonsterhud.c, kept apart because its declarations differ from its neighbours'. */
/* 800BC420 size 0x320 tested: which 0/1 = monster values 1A4/1AC, style up/down/equal against the card base value | live: called: row 0 changes ATK, row 1 DEF, colour argument works */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
typedef struct DigitAnims {
    void *figure;               /* 0 to 9, 10: empty */
    void *colour;
} DigitAnims;
typedef struct DigitRow {
    DigitAnims digits[4];
} DigitRow;
typedef struct ModelRow {
    void *models[4];
} ModelRow;
typedef struct MonsterHud {
    void *gaugeData;            /* 0x000 */
    void *frameData;            /* 0x004 */
    void *digitData[2][4];      /* 0x008 */
    void *frameRes;             /* 0x028 */
    void *digitRes;             /* 0x02C */
    void *frameModel;           /* 0x030 */
    void *gaugeModel;           /* 0x034 */
    ModelRow digitModels[2];   /* 0x038 */
    void *frameAnims[4];        /* 0x058 */
    void *gaugeAnims[1];        /* 0x068 */
    DigitRow digitAnims[2];     /* 0x06C */
    s32 isLoaded;               /* 0x0AC */
    s32 isVisible;              /* 0x0B0 */
    VEC3 framePos;              /* 0x0B4 */
    VEC3 digitPos[2][4];        /* 0x0C0 */
    VEC3 offset;                /* 0x120 */
    VEC3 scale;                 /* 0x12C */
    f32 gauge;                  /* 0x138 */
} MonsterHud;
void Anm_SetFrame(void *self, f32 frame);
void *Anm_GetObj(void *self);
void Model_SetAnim(void *model, void *animObj);
static inline DigitRow *MonsterHud_GetAnims(MonsterHud *self, s32 row) { return &self->digitAnims[row]; }
static inline ModelRow *MonsterHud_GetModels(MonsterHud *self, s32 row) { return &self->digitModels[row]; }

/* Shows a number of up to four digits; the digits in front stay empty. */
void RaceMonsterHud_SetNumber(MonsterHud *self, s32 row, s32 value, s32 colour) {
    if (value < 0) {
        value = 0;
    }
    if (value >= 1000) {
        Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[0].figure, value % 10000 / 1000);
    } else {
        Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[0].figure, 10.0f);
    }
    Model_SetAnim(MonsterHud_GetModels(self, row)->models[0], Anm_GetObj(MonsterHud_GetAnims(self, row)->digits[0].figure));
    Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[0].colour, colour);
    Model_SetAnim(MonsterHud_GetModels(self, row)->models[0], Anm_GetObj(MonsterHud_GetAnims(self, row)->digits[0].colour));
    if (value >= 100) {
        Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[1].figure, value % 1000 / 100);
    } else {
        Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[1].figure, 10.0f);
    }
    Model_SetAnim(MonsterHud_GetModels(self, row)->models[1], Anm_GetObj(MonsterHud_GetAnims(self, row)->digits[1].figure));
    Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[1].colour, colour);
    Model_SetAnim(MonsterHud_GetModels(self, row)->models[1], Anm_GetObj(MonsterHud_GetAnims(self, row)->digits[1].colour));
    if (value >= 10) {
        Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[2].figure, value % 100 / 10);
    } else {
        Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[2].figure, 10.0f);
    }
    Model_SetAnim(MonsterHud_GetModels(self, row)->models[2], Anm_GetObj(MonsterHud_GetAnims(self, row)->digits[2].figure));
    Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[2].colour, colour);
    Model_SetAnim(MonsterHud_GetModels(self, row)->models[2], Anm_GetObj(MonsterHud_GetAnims(self, row)->digits[2].colour));
    Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[3].figure, value % 10);
    Model_SetAnim(MonsterHud_GetModels(self, row)->models[3], Anm_GetObj(MonsterHud_GetAnims(self, row)->digits[3].figure));
    Anm_SetFrame(MonsterHud_GetAnims(self, row)->digits[3].colour, colour);
    Model_SetAnim(MonsterHud_GetModels(self, row)->models[3], Anm_GetObj(MonsterHud_GetAnims(self, row)->digits[3].colour));
}
}
#pragma cplusplus reset
