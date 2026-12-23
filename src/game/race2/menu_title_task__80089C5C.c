/* game/race2/menu_title_task__80089C5C.c: TitleDisp_Load. Belongs to game/race2/menu_title_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80089C5C size 0x22C proven: builds title models from TitleFiles */
#include "wb/race2.h"

#pragma use_lmw_stmw off
void *operator_new(u32 size, s32 heap);
typedef struct TitleDisp {
    void *model[2]; /* 0x0 background and logo position */
    void *res; /* 0x8 */
    Vec3f pos; /* 0xC */
    Anm *anm[2]; /* 0x18 */
} TitleDisp;
typedef struct ResNodeData {
    u8 unk0[0x38];
    Vec3f trans; /* 0x38 */
} ResNodeData;
typedef struct ResNode { ResNodeData *data; } ResNode;
typedef struct Graphics { u8 unk0[0x18]; u8 isWide; /* 0x18 */ } Graphics;
extern Graphics *g_graphics;
extern char lbl_80268760[2][0x40]; /* model name for 4:3 and wide */
extern char lbl_802687E0[2][0x40]; /* animation name for 4:3 and wide */
extern s32 lbl_803B1260[2]; /* animation kind */
extern const char lbl_80250968[]; /* position node name */
extern const char lbl_80267C48[];
extern const char lbl_80267C2C[];
extern const char lbl_803B11B0[4];
extern const char lbl_803B1258[4];
void *TitleFiles_GetBg(TitleFiles *self);
void *TitleFiles_GetPos(TitleFiles *self);
void *G3dResource_ctor(void *self, void *file);
void *Model_ctorResByName(void *self, void *res, const char *name);
void *Model_ctorFile(void *self, void *file, s32 index);
void Model_ClearOutlineIds(void *self);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 attach);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);

#pragma dont_inline off
#pragma inline_depth(8)
static inline ResNodeData *ResNode_Ref(ResNode *node) {
    if (node->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 44, lbl_80267C2C, lbl_803B11B0, lbl_803B1258);
    }
    return node->data;
}

/* Creates the title picture from the loaded files. Normal and wide screen use different models and animations. */
void TitleDisp_Load(TitleDisp *self, TitleFiles *files) {
    void *file;
    void *model;
    void *res;
    s32 isWide = 0;
    s32 j;
    s32 i;
    Vec3f pos;
    ResNode node;

    /* Entry 1 of the name tables is for the wide screen, entry 0 for the normal one. */
    if (g_graphics->isWide != 0) {
        isWide = 1;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
    file = TitleFiles_GetBg(files);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    for (j = 0; j < 1; j++) {
        if (isWide != 0) {
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, lbl_80268760[1]);
            }
            self->model[j] = model;
        } else {
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, lbl_80268760[0]);
            }
            self->model[j] = model;
        }
    }
    Model_ClearOutlineIds(self->model[0]);
    /* Two animations of different kinds. */
    for (i = 0; i < 2; i++) {
        Anm *anm;
        if (isWide != 0) {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->model[0], lbl_803B1260[i], lbl_802687E0[1], 1);
            }
            self->anm[i] = anm;
        } else {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->model[0], lbl_803B1260[i], lbl_802687E0[0], 1);
            }
            self->anm[i] = anm;
        }
    }
    /* A second model only holds the position of the picture. */
    file = TitleFiles_GetPos(files);
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->model[1] = model;
    node.data = NULL;
    if (Model_FindNode(self->model[1], lbl_80250968, &node) != 0) {
        ResNodeData *data = ResNode_Ref(&node);
        self->pos.x = data->trans.x;
        self->pos.y = data->trans.y;
        self->pos.z = data->trans.z;
    }
}
