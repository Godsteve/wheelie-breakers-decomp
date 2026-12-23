/* game/story/race_racedeckhud__800C5F54.c: RaceDeckHud_Load. Belongs to game/story/race_racedeckhud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C5F54 size 0xC9C tested: loads models h02_01/h03_01 and digits | live: off: 0 model pointers */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
#pragma use_lmw_stmw off
extern "C" {
typedef struct ResNodeData ResNodeData;
typedef ResNodeData *ResNode;
typedef struct DeckHud {
    void *cardData[2];          /* 0x00 */
    void *warningData;          /* 0x08 */
    void *res;                  /* 0x0C */
    void *cardRes;              /* 0x10 */
    void *frameModel;           /* 0x14 */
    void *deckModel;            /* 0x18 */
    void *drawModel;            /* 0x1C */
    void *digitModels[2];       /* 0x20: tens, ones */
    void *warningModel;         /* 0x28 */
    void *deckAnims[1];         /* 0x2C */
    void *drawAnims[1];         /* 0x30 */
    void *digitAnims[2];        /* 0x34 */
    void *warningAnims[3];      /* 0x3C */
    s32 screenKind;             /* 0x48: 0 whole picture, 1 halves, 2 quarters */
    s32 unk4C;                  /* 0x4C */
    s32 isVisible;              /* 0x50 */
    s32 deckState;              /* 0x54 */
    s32 drawState;              /* 0x58 */
    s32 warningState;           /* 0x5C */
    VEC3 pos;                   /* 0x60 */
    VEC3 digitPos[2];           /* 0x6C */
    VEC3 scale;                 /* 0x84 */
} DeckHud;
typedef struct RaceFiles {
    u8 unk0[0x73C];
    s32 screenCount;            /* 0x73C */
} RaceFiles;
/* nw4r::g3d::ResNode: one node of a model file */
struct ResNodeData {
    u8 unk0[0x38];
    VEC3 translate;             /* 0x38 */
};
typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
extern Vec3f gRaceHudScale;
extern s32 gRaceHudWideOffset;
extern void *g_sceneManager;
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B14B8[4]; /* "ref" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void *RaceResource_GetRaceGuiFile(RaceFiles *self, s32 file);
u32 RaceResource_GetRaceGuiFileSize(RaceFiles *self, s32 file);
void *RaceResource_GetRaceGuiTexture(RaceFiles *self);
void *operator_new_array(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
void *operator_new(u32 size, s32 heap);
void *G3dResource_ctor(void *self, void *data);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 flag);
void Model_BindAllTextures(void *self, void *resource);
void Model_ClearOutlineIds(void *self);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_SetRate(void *self, f32 rate);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);

/* the wrapper class only holds the pointer; its methods check it on every use */
static inline ResNodeData *ResNode_ref(ResNode *self, const char *method) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, method);
    }
    return *self;
}

/* Reads the places of the two digits from the layout model, spread out for a wide screen. */
static inline void Digits_GetPos(DeckHud *self, void *layout, const char (*names)[0x10], ResNode &node, s32 centre, const s32 (*sides)[3], s32 screen, s32 &i) {
    for (i = 0; i < 2; i++) {
        if (Model_FindNode(layout, names[i], &node)) {
            const VEC3 &translate = ResNode_ref(&node, lbl_803B14B8)->translate;
            self->digitPos[i].x = translate.x;
            self->digitPos[i].y = translate.y;
            self->digitPos[i].z = translate.z;
            s32 side = sides[screen][self->screenKind];
            self->digitPos[i].x = self->scale.x * (self->digitPos[i].x - centre) + (centre + side * gRaceHudWideOffset);
        }
    }
}

static inline void Layout_Load(void *&layout, void *file, s32 screen) {
    void *model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, file, screen);
    }
    layout = model;
}

/* Loads the deck display: the deck with the two digits for the cards that are left, the flash of the deck, the
 * Full Hand warning and the large picture of the drawn card. */
void RaceDeckHud_Load(DeckHud *self, RaceFiles *files, s32 screen) {
    s32 digit;
    void *model;
    s32 card;
    s32 j;
    void *layout;
    const s32 deckAnimKinds[1] = {2};
    const s32 drawAnimKinds[1] = {2};
    const s32 digitAnimKinds[1] = {4};
    const s32 warningAnimKinds[3] = {0, 2, 4};
    const char deckAnimNames[1][0x10] = {"h02_01"};
    const char drawAnimNames[1][0x10] = {"h03_01"};
    const char digitAnimNames[1][0x10] = {"b02_02"};
    const char warningAnimNames[3][3][0x10] = {{"a00_10", "a00_10", "a01_05"}, {"a00_11", "a00_10", "a01_05"}, {"a00_11", "a00_10", "a01_05"}};
    const char nodeName[0x10] = "Model1";
    const char digitNodeNames[2][0x10] = {"Model2", "Model3"};
    const s32 wideSides[4][3] = {{1, 0, 0}, {1, 1, 1}, {1, 0, 0}, {1, 1, 1}};
    void *file;
    u32 size;
    void *res;
    void *anm;

    if (files->screenCount <= 1) {
        self->screenKind = 0;
    } else if (files->screenCount <= 2) {
        self->screenKind = 1;
    } else {
        self->screenKind = 2;
    }
    file = RaceResource_GetRaceGuiFile(files, 66);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    file = RaceResource_GetRaceGuiFile(files, 15);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->cardRes = res;

    file = RaceResource_GetRaceGuiFile(files, 0x3F);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->frameModel = model;
    Model_BindAllTextures(self->frameModel, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->frameModel);

    file = RaceResource_GetRaceGuiFile(files, 0x40);
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->deckModel = model;
    Model_BindAllTextures(self->deckModel, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->deckModel);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->deckModel, deckAnimKinds[i], deckAnimNames[i], 1);
        }
        self->deckAnims[i] = anm;
    }

    file = RaceResource_GetRaceGuiFile(files, 0x41);
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->drawModel = model;
    Model_BindAllTextures(self->drawModel, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->drawModel);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->drawModel, drawAnimKinds[i], drawAnimNames[i], 1);
        }
        self->drawAnims[i] = anm;
    }

    if (files->screenCount < 2) {
        file = RaceResource_GetRaceGuiFile(files, 0x1);
        size = RaceResource_GetRaceGuiFileSize(files, 0x1);
    } else {
        file = RaceResource_GetRaceGuiFile(files, 0x2);
        size = RaceResource_GetRaceGuiFileSize(files, 0x2);
    }
    for (card = 0; card < 2; card++) {
        self->cardData[card] = operator_new_array(size, 1);
        memcpy(self->cardData[card], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->cardData[card], 0);
        }
        self->digitModels[card] = model;
        Model_BindAllTextures(self->digitModels[card], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->digitModels[card]);
    }
    for (s32 i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            s32 index = j + i;

            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->cardRes, self->digitModels[i], digitAnimKinds[j], digitAnimNames[j], 1);
            }
            self->digitAnims[index] = anm;
            if (j == 0) {
                Anm_SetRate(self->digitAnims[index], 0.0f);
            }
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x5);
    size = RaceResource_GetRaceGuiFileSize(files, 0x5);
    self->warningData = operator_new_array(size, 1);
    memcpy(self->warningData, file, size);
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->warningData, 0);
    }
    self->warningModel = model;
    Model_BindAllTextures(self->warningModel, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->warningModel);
    for (s32 i = 0; i < 3; i++) {
        if (i == 2) {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->cardRes, self->warningModel, warningAnimKinds[i], warningAnimNames[self->screenKind][i], 1);
            }
            self->warningAnims[i] = anm;
            Anm_SetRate(self->warningAnims[i], 0.0f);
        } else {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->warningModel, warningAnimKinds[i], warningAnimNames[self->screenKind][i], 1);
            }
            self->warningAnims[i] = anm;
        }
    }
    Vec3f scale = gRaceHudScale;
    self->scale = *(VEC3 *)&scale;

    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    s32 centre;
    if (files->screenCount < 2) {
        centre = (x + width) / 2;
    } else {
        switch (screen) {
        case 1:
        case 3:
            centre = (x + width) * 3 / 4;
            break;
        case 2:
        default:
            centre = (x + width) / 4;
            break;
        }
    }

    void *layoutFile = RaceResource_GetRaceGuiFile(files, 0x43);
    Layout_Load(layout, layoutFile, screen);
    ResNode node = NULL;
    if (Model_FindNode(layout, nodeName, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B14B8)->translate;
        self->pos.x = translate.x;
        self->pos.y = translate.y;
        self->pos.z = translate.z;
        s32 side = wideSides[screen][self->screenKind];
        self->pos.x = self->scale.x * (self->pos.x - centre) + (centre + side * gRaceHudWideOffset);
    }
    
    Digits_GetPos(self, layout, digitNodeNames, node, centre, wideSides, screen, digit);
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }
}
}
#pragma cplusplus reset
