/* game/race1/race_stage__800542C4.c: Stage_ParseStageInfo. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 800542C4 size 0x458 proven: parser for the stage info text */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
extern "C" {
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_RotateY(Mtx34 *self, f32 angle);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Mtx34_Inverse(Mtx34 *self);
VEC3 Mtx34_GetTrans(const Mtx34 *self);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *vec);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
}
/* a line that is tested against the course; same layout as HitRay */
typedef struct CourseRay {
    VEC3 start; /* 0x0 */
    VEC3 end; /* 0xC */
    u32 mask; /* 0x18 */
    s32 ownerId; /* 0x1C */
    VEC3 hitPos; /* 0x20 */
    VEC3 hitNormal; /* 0x2C */
    f32 hitRate; /* 0x38 */
    u32 hitAttr; /* 0x3C */
    u8 hit; /* 0x40 */
    void *lastVertex; /* 0x44 */
} CourseRay; /* size 0x48 */
/* visibility box of an area */
typedef struct StageArea {
    s32 nodeId; /* 0x0 */
    VEC3 center; /* 0x4 */
    VEC3 min; /* 0x10 */
    VEC3 max; /* 0x1C */
    VEC3 rot; /* 0x28 */
} StageArea; /* size 0x34 */
/* Stage with the fields found so far */
typedef struct StageEx {
    void *res; /* 0x0 RaceResource */
    void **areaModels; /* 0x4 */
    void **cullers; /* 0x8 */
    void **areaAnims; /* 0xC */
    s32 modelCount; /* 0x10 */
    s32 areaCount; /* 0x14 */
    u8 hasBase; /* 0x18 */
    void *skyModel; /* 0x1C */
    void *posModel; /* 0x20 */
    void *drawPointModel[30]; /* 0x24 */
    void *drawPointAnim[30]; /* 0x9C */
    void *drawPointGlow[30]; /* 0x114 */
    void *drawPointGlowAnim[30]; /* 0x18C */
    void *actionPointRes; /* 0x204 */
    void *actionPointModel[30]; /* 0x208 */
    void *actionPointAnim[30]; /* 0x280 */
    void *actionPointGlow[30]; /* 0x2F8 */
    void *actionPointGlowAnim[30]; /* 0x370 */
    void *unk3E8[3]; /* 0x3E8 */
    void *goalModel; /* 0x3F4 */
    Mtx34 goalMtx; /* 0x3F8 */
    void *unk428; /* 0x428 */
    StageHit *hit; /* 0x42C */
    HitGroup *hitGroup; /* 0x430 */
    StagePath *path; /* 0x434 */
    StagePath *aiPath; /* 0x438 */
    StagePath *outlineLeft; /* 0x43C */
    StagePath *outlineRight; /* 0x440 */
    VEC3 goalPostLeft; /* 0x444 */
    VEC3 goalPostRight; /* 0x450 */
    f32 goalCoursePos; /* 0x45C */
    u8 reversed; /* 0x460 */
    s32 drawPointCount; /* 0x464 */
    VEC3 drawPointPos[30]; /* 0x468 */
    Mtx34 drawPointMtx[30]; /* 0x5D0 */
    s16 drawPointFlags[30]; /* 0xB70 1 = taken */
    s16 drawPointTimer[30]; /* 0xBAC frames until it comes back */
    s32 actionPointCount; /* 0xBE8 */
    VEC3 actionPointPos[20]; /* 0xBEC */
    Mtx34 actionPointMtx[20]; /* 0xCDC */
    s16 actionPointFlags[20]; /* 0x109C 1 = taken */
    s16 actionPointTimer[20]; /* 0x10C4 */
    s16 visibleListA[30][30]; /* 0x10EC */
    s16 visibleListB[30][30]; /* 0x17F4 */
    StageArea areas[30]; /* 0x1EFC */
    u8 areaVisible[30]; /* 0x2514 */
    u8 hasLightColor; /* 0x2532 */
    u8 ambientColor[3]; /* 0x2533 */
    u8 unk2536[0x3C2]; /* 0x2536 */
    s32 stageNo; /* 0x28F8 */
    u32 flags; /* 0x28FC */
    f32 courseLength; /* 0x2900 */
    f32 *segmentLength; /* 0x2904 */
    f32 goalDistance; /* 0x2908 */
    u8 bikeColor[3][3]; /* 0x290C */
    void *lensFlare; /* 0x2918 */
    s32 viewCount; /* 0x291C */
    u8 hasLensFlare; /* 0x2920 */
    u8 unk2921[0x3];
} StageEx; /* size 0x2924 */
/* CLensFlare: the light source is shown where the sun of the stage stands */
struct LensFlare {
    u8 unk0[0x8];
    VEC3 pos; /* 0x8 */

    void SetPos(VEC3 p) {
        pos = p;
    }
};
extern "C" {
extern void *g_graphics;
extern const char sStageStrings[];
int strncmp(const char *a, const char *b, u32 count);
u32 strlen(const char *text);
s32 atoi(const char *text);
int sscanf(const char *text, const char *format, ...);
void *memcpy(void *dst, const void *src, u32 size);
void *operator_new_array(u32 size, s32 heap);
void __dl__FPv(void *ptr);
void Memory_ProcessFrees(void);
const void *RaceResource_GetStageInfo(void *self, s32 *size);
void Stage_SplitKeyValue(const char *line, char *key, char *value);
void Stage_ParseBikeColor(StageEx *self, s32 colorNo, const char *text);
void CLwGraphics_SetClearColor(void *self, u8 r, u8 g, u8 b);

/* reads the settings of the stage: a text with one "name:value" per line */
void Stage_ParseStageInfo(StageEx *self, void *res) {
    char key[128];
    char value[128];
    f32 z;
    f32 y;
    f32 x;
    s32 size;
    const void *file = RaceResource_GetStageInfo(res, &size);
    char *text = (char *)operator_new_array(size + 1, 1);
    char *p = text;

    memcpy(text, file, size);
    text[size] = 0;

    char *end = text + size;
    char *line = text;
    for (; p <= end; p++) {
        if (*p == '\r' || *p == '\n' || *p == '\0' || p == end) {
            *p = '\0';
            Stage_SplitKeyValue(line, key, value);
            if (strncmp(key, sStageStrings + 0x3E, 11) == 0) {
                char number[64];
                s32 count = 0;
                s32 length = strlen(value);
                s32 part = 0;

                for (s32 i = 0; i <= length; i++) {
                    if (value[i] == ',' || value[i] == '\r' || value[i] == '\n' || value[i] == '\0') {
                        number[count] = '\0';
                        switch (part) {
                        case 0:
                            self->ambientColor[part++] = atoi(number);
                            break;
                        case 1:
                            self->ambientColor[part++] = atoi(number);
                            break;
                        case 2:
                            self->ambientColor[part++] = atoi(number);
                            break;
                        }
                        count = 0;
                    } else {
                        number[count] = value[i];
                        count++;
                    }
                }
                self->hasLightColor = 1;
            } else if (strncmp(key, sStageStrings + 0x4A, 9) == 0) {
                char number[64];
                u8 r = 0;
                u8 g = 0;
                u8 b = 0;
                s32 count = 0;
                s32 length = strlen(value);
                s32 part = 0;

                for (s32 i = 0; i <= length; i++) {
                    if (value[i] == ',' || value[i] == '\r' || value[i] == '\n' || value[i] == '\0') {
                        number[count] = '\0';
                        switch (part) {
                        case 0:
                            r = atoi(number);
                            part++;
                            break;
                        case 1:
                            g = atoi(number);
                            part++;
                            break;
                        case 2:
                            b = atoi(number);
                            part++;
                            break;
                        }
                        count = 0;
                    } else {
                        number[count] = value[i];
                        count++;
                    }
                }
                CLwGraphics_SetClearColor(g_graphics, r, g, b);
            } else if (strncmp(key, sStageStrings + 0x54, 10) == 0) {
                Stage_ParseBikeColor(self, 0, value);
            } else if (strncmp(key, sStageStrings + 0x5F, 10) == 0) {
                Stage_ParseBikeColor(self, 1, value);
            } else if (strncmp(key, sStageStrings + 0x6A, 10) == 0) {
                Stage_ParseBikeColor(self, 2, value);
            } else if (strncmp(key, sStageStrings + 0x75, 9) == 0) {

                self->hasLensFlare = 1;
                sscanf(value, sStageStrings + 0x7F, &x, &y, &z);

                VEC3 pos;
                pos.x = x;
                pos.y = y;
                pos.z = z;
                pos = Vec3_Normalize(pos);
                pos *= 2000.0f;
                ((LensFlare *)self->lensFlare)->SetPos(pos);
            }
            line = p + 1;
        }
    }
    if (text != NULL) {
        __dl__FPv(text);
    }
    Memory_ProcessFrees();
}
}
#pragma cplusplus reset
