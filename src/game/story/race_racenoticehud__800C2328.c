/* game/story/race_racenoticehud__800C2328.c: RaceNoticeHud_Load. Belongs to game/story/race_racenoticehud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C2328 size 0x2618 tested: loads f01_01..f14_02 | live: off: 0 model pointers */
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
typedef struct NoticeHud {
    void *noticeData;           /* 0x000 */
    void *digitData[6];         /* 0x004 */
    void *res;                  /* 0x01C */
    void *cardRes;              /* 0x020 */
    void *noticeModels[13];     /* 0x024: one per notice */
    void *messageModels[2];     /* 0x058 */
    void *digitModels[6];       /* 0x060 */
    void *startAnims[2];        /* 0x078 */
    void *goalAnims[4];         /* 0x080: two to come in, two to go out */
    void *noticeAnims[11];      /* 0x090: notices 2 to 12 */
    void *messageAnims[2][2];   /* 0x0BC */
    void *digitAnims[6][3];     /* 0x0CC: comes in, goes out, digit */
    s32 screenKind;             /* 0x114: 0 whole picture, 1 part of it */
    s32 states[16];             /* 0x118 */
    VEC3 linePos;               /* 0x158 */
    VEC3 countPos;              /* 0x164 */
    VEC3 messagePos[2];         /* 0x170 */
    VEC3 digitPos[6];           /* 0x188 */
    VEC3 scale;                 /* 0x1D0 */
} NoticeHud;
typedef struct RaceFiles {
    u8 unk0[0x72C];
    s32 gameMode;               /* 0x72C */
    u8 unk730[0xC];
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
extern void *g_sceneManager;
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B14A8[4]; /* "ref" */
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

static inline void *Layout_New(void *file, s32 screen) {
    void *model = operator_new(0x34, 1);

    if (model != NULL) {
        model = Model_ctorFile(model, file, screen);
    }
    return model;
}

static inline void Layout_Load(void *&layout, void *file, s32 screen) {
    void *model = operator_new(0x34, 1);
    if (model != NULL) { model = Model_ctorFile(model, file, screen); }
    layout = model;
}

static inline void Layout_Delete(void *model) { if (model != NULL) { Model_dtor(model, 1); } }

/* Reads the places of the six digits from the layout model, spread out for a wide screen. */
static inline void Digits_GetPos(NoticeHud *self, void *layout, const char (*names)[0x10], ResNode &node, s32 centre, s32 &i) {
    for (i = 0; i < 6; i++) {
        if (Model_FindNode(layout, names[i], &node)) {
            const VEC3 &translate = ResNode_ref(&node, lbl_803B14A8)->translate;
            self->digitPos[i].x = translate.x;
            self->digitPos[i].y = translate.y;
            self->digitPos[i].z = translate.z;
            self->digitPos[i].x = self->scale.x * (self->digitPos[i].x - centre) + centre;
        }
    }
}

/* Loads the notices of one player: start, goal, the hints and the number of the message. */
void RaceNoticeHud_Load(NoticeHud *self, RaceFiles *files, s32 screen) {
    s32 j;
    void *layout;
    const s32 startAnimKinds[2] = {0, 2};
    const s32 goalAnimKinds[4] = {0, 2, 0, 2};
    const s32 animKinds03[1] = {2};
    const s32 animKinds04[1] = {2};
    const s32 animKinds05[1] = {2};
    const s32 animKinds06[1] = {2};
    const s32 animKinds07[1] = {2};
    const s32 animKinds08[1] = {2};
    const s32 animKinds09[1] = {2};
    const s32 animKinds10[1] = {2};
    const s32 animKinds11[1] = {2};
    const s32 animKinds12[1] = {2};
    const s32 animKinds13[1] = {2};
    const s32 messageAnimKinds[2] = {2, 2};
    const s32 message2AnimKinds[2] = {2, 2};
    const s32 digitAnimKinds[3] = {2, 2, 4};
    const char startAnimNames[2][2][0x40] = {{"f01_01", "f01_01"}, {"f01s_01", "f01_01"}};
    const char goalAnimNames[2][4][0x10] = {{"f02_01", "f02_01", "f02_02", "f02_02"}, {"f02s_01", "f02_01", "f02s_02", "f02_02"}};
    const char animNames03[1][0x10] = {"f03_01"};
    const char animNames04[1][0x10] = {"f04_01"};
    const char animNames05[1][0x10] = {"f05_01"};
    const char animNames06[1][0x10] = {"f06_01"};
    const char animNames07[1][0x10] = {"f07_01"};
    const char animNames08[1][0x10] = {"f08_01"};
    const char animNames09[1][0x10] = {"f09_01"};
    const char animNames10[1][0x10] = {"f10_01"};
    const char animNames11[1][0x10] = {"f11_01"};
    const char animNames12[1][0x10] = {"f12_01"};
    const char animNames13[1][0x10] = {"f13_01"};
    const char messageAnimNames[2][0x10] = {"f14_01", "f14_02"};
    const char message2AnimNames[2][0x10] = {"f14_01", "f14_02"};
    const char digitAnimNames[3][0x10] = {"f14_01", "f14_02", "b02_02"};
    const char lineNodeName[0x10] = "Model0";
    const char messageNodeName[0x10] = "Model1";
    const char message2NodeName[0x10] = "Model2";
    const char digitNodeNames[18][0x10] = {"Model3", "Model4", "Model5", "Model6", "Model7", "Model8"};
    void *file;
    u32 size;
    void *res;
    void *model;
    void *anm;

    if (files->screenCount <= 1) {
        self->screenKind = 0;
    } else {
        self->screenKind = 1;
    }
    file = RaceResource_GetRaceGuiFile(files, 0x3C);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    file = RaceResource_GetRaceGuiFile(files, 0xF);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->cardRes = res;

    file = RaceResource_GetRaceGuiFile(files, 0x3A);
    size = RaceResource_GetRaceGuiFileSize(files, 0x3A);
    self->noticeData = operator_new_array(size, 1);
    memcpy(self->noticeData, file, size);
    if (files->gameMode != 1) {
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->noticeData, 0);
        }
        self->noticeModels[0] = model;
    } else {
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->noticeData, 13);
        }
        self->noticeModels[0] = model;
    }
    Model_BindAllTextures(self->noticeModels[0], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[0]);
    for (s32 i = 0; i < 2; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[0], startAnimKinds[i], startAnimNames[self->screenKind][i], 1);
        }
        self->startAnims[i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 1);
    }
    self->noticeModels[1] = model;
    Model_BindAllTextures(self->noticeModels[1], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[1]);
    for (s32 i = 0; i < 4; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[1], goalAnimKinds[i], goalAnimNames[self->screenKind][i], 1);
        }
        self->goalAnims[i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 2);
    }
    self->noticeModels[2] = model;
    Model_BindAllTextures(self->noticeModels[2], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[2]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[2], animKinds03[i], animNames03[i], 1);
        }
        self->noticeAnims[0 + i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 3);
    }
    self->noticeModels[3] = model;
    Model_BindAllTextures(self->noticeModels[3], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[3]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[3], animKinds04[i], animNames04[i], 1);
        }
        self->noticeAnims[1 + i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 4);
    }
    self->noticeModels[4] = model;
    Model_BindAllTextures(self->noticeModels[4], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[4]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[4], animKinds05[i], animNames05[i], 1);
        }
        self->noticeAnims[2 + i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 5);
    }
    self->noticeModels[5] = model;
    Model_BindAllTextures(self->noticeModels[5], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[5]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[5], animKinds06[i], animNames06[i], 1);
        }
        self->noticeAnims[3 + i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 6);
    }
    self->noticeModels[6] = model;
    Model_BindAllTextures(self->noticeModels[6], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[6]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[6], animKinds07[i], animNames07[i], 1);
        }
        self->noticeAnims[4 + i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 7);
    }
    self->noticeModels[7] = model;
    Model_BindAllTextures(self->noticeModels[7], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[7]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[7], animKinds08[i], animNames08[i], 1);
        }
        self->noticeAnims[5 + i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 8);
    }
    self->noticeModels[8] = model;
    Model_BindAllTextures(self->noticeModels[8], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[8]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[8], animKinds09[i], animNames09[i], 1);
        }
        self->noticeAnims[6 + i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 9);
    }
    self->noticeModels[9] = model;
    Model_BindAllTextures(self->noticeModels[9], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[9]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[9], animKinds10[i], animNames10[i], 1);
        }
        self->noticeAnims[7 + i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 10);
    }
    self->noticeModels[10] = model;
    Model_BindAllTextures(self->noticeModels[10], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[10]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[10], animKinds11[i], animNames11[i], 1);
        }
        self->noticeAnims[8 + i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 11);
    }
    self->noticeModels[11] = model;
    Model_BindAllTextures(self->noticeModels[11], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[11]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[11], animKinds12[i], animNames12[i], 1);
        }
        self->noticeAnims[9 + i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->noticeData, 12);
    }
    self->noticeModels[12] = model;
    Model_BindAllTextures(self->noticeModels[12], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->noticeModels[12]);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->noticeModels[12], animKinds13[i], animNames13[i], 1);
        }
        self->noticeAnims[10 + i] = anm;
    }

    file = RaceResource_GetRaceGuiFile(files, 0x3B);
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->messageModels[0] = model;
    Model_BindAllTextures(self->messageModels[0], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->messageModels[0]);
    for (s32 i = 0; i < 2; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->messageModels[0], messageAnimKinds[i], messageAnimNames[i], 1);
        }
        self->messageAnims[0][i] = anm;
    }
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 1);
    }
    self->messageModels[1] = model;
    Model_BindAllTextures(self->messageModels[1], RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->messageModels[1]);
    for (s32 i = 0; i < 2; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->messageModels[1], message2AnimKinds[i], message2AnimNames[i], 1);
        }
        self->messageAnims[1][i] = anm;
    }

    file = RaceResource_GetRaceGuiFile(files, 0x3);
    size = RaceResource_GetRaceGuiFileSize(files, 0x3);
    for (s32 i = 0; i < 6; i++) {
        self->digitData[i] = operator_new_array(size, 1);
        memcpy(self->digitData[i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->digitData[i], 0);
        }
        self->digitModels[i] = model;
        Model_BindAllTextures(self->digitModels[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->digitModels[i]);
    }
    for (s32 i = 0; i < 6; i++) {
        for (j = 0; j < 3; j++) {
            s32 index = j + i * 3;

            if (j == 2) {
                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->cardRes, self->digitModels[i], digitAnimKinds[j], digitAnimNames[j], 1);
                }
                self->digitAnims[0][index] = anm;
                Anm_SetRate(self->digitAnims[0][index], 0.0f);
            } else {
                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, self->digitModels[i], digitAnimKinds[j], digitAnimNames[j], 1);
                }
                self->digitAnims[0][index] = anm;
            }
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

    file = RaceResource_GetRaceGuiFile(files, 0x3D);
    layout = Layout_New(file, screen);
    ResNode node = NULL;
    if (Model_FindNode(layout, lineNodeName, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B14A8)->translate;
        self->linePos.x = translate.x;
        self->linePos.y = translate.y;
        self->linePos.z = translate.z;
        self->linePos.x = self->scale.x * (self->linePos.x - centre) + centre;
    }
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }
    if (files->screenCount < 3) {
        self->countPos.x = self->linePos.x;
        self->countPos.y = self->linePos.y;
        self->countPos.z = self->linePos.z;
    } else {
        const char countNodeNames[4][0x10] = {"Model1", "Model2", "Model3", "Model4"};

        file = RaceResource_GetRaceGuiFile(files, 0x38);
        layout = Layout_New(file, 0);
        if (Model_FindNode(layout, countNodeNames[screen], &node)) {
            const VEC3 &translate = ResNode_ref(&node, lbl_803B14A8)->translate;
            self->countPos.x = translate.x;
            self->countPos.y = translate.y;
            self->countPos.z = translate.z;
            self->countPos.x = self->scale.x * (self->countPos.x - centre) + centre;
        }
        if (layout != NULL) {
            Model_dtor(layout, 1);
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x3E);
    Layout_Load(layout, file, screen);
    if (Model_FindNode(layout, messageNodeName, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B14A8)->translate;
        self->messagePos[0].x = translate.x;
        self->messagePos[0].y = translate.y;
        self->messagePos[0].z = translate.z;
        self->messagePos[0].x = self->scale.x * (self->messagePos[0].x - centre) + centre;
    }
    if (Model_FindNode(layout, message2NodeName, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B14A8)->translate;
        self->messagePos[1].x = translate.x;
        self->messagePos[1].y = translate.y;
        self->messagePos[1].z = translate.z;
        self->messagePos[1].x = self->scale.x * (self->messagePos[1].x - centre) + centre;
    }
    s32 digit;
    Digits_GetPos(self, layout, digitNodeNames, node, centre, digit);
    Layout_Delete(layout);
}
}
#pragma cplusplus reset
