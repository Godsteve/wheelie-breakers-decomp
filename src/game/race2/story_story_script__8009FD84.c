/* game/race2/story_story_script__8009FD84.c: StoryScript_Setup. Belongs to game/race2/story_story_script.c, kept apart because its declarations differ from its neighbours'. */
/* 8009FD84 size 0x3DC proven: waits files, reads Model0..4 positions of a7000, builds text layout */
#include "wb/race2.h"

/* wb-in-file: only the same behind its real neighbours */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3e.h"
extern "C" {
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B12D8[8]; /* "ref" */
extern void *g_sceneManager;
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *fmt, ...);
struct GraphicsWide {
    u8 unk0[0x18];
    u8 isWide; /* 0x18 */
};
extern GraphicsWide *g_graphics;
/* nw4r::g3d::ResNode */
struct ResNodeData {
    u8 unk0[0x38];
    VEC3 translate; /* 0x38 */
};
struct ResNode {
    ResNodeData *data;
};
static inline ResNodeData &ResNode_Ref(ResNode *self) {
    if (self->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B12D8);
    }
    return *self->data;
}
struct TextPane {
    VEC3 pos; /* 0x0 */
    VEC3 scale; /* 0xC */
};
struct TextPaneSet {
    VEC3 pos; /* 0x0 */
    TextPane *panes; /* 0xC */
    u32 count; /* 0x10 */
};
void *operator_new(u32 size, s32 heap);
void ScriptResource_Update(void *self);
u32 ScriptReader_IsReady(void *self);
u32 ScriptResource_IsReady(void *self);
void *ScriptResource_GetPosData(void *self);
void *ScriptResource_GetWindowData(void *self);
void *G3dResource_ctor(void *self, void *data);
void *G3dResource_dtor(void *self, s32 mode);
void *Model_ctorRes(void *self, void *res, s32 index);
void *Model_ctorResByName(void *self, void *res, const char *name);
void *Model_dtor(void *self, s32 mode);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
TextPaneSet *CTextPaneSet_ctor(TextPaneSet *self);
void CTextPaneSet_CreateFromNode(TextPaneSet *self, ResNode *node);
TextPane *CTextPaneSet_GetPane(TextPaneSet *self, u32 index);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
void *CScriptTextWindow_ctor(void *resource, const char *name);
void CScriptObjBase_SetPos(void *self, VEC3 *pos);
struct StoryVec3 { f32 x, y, z; };
struct ScriptSeEntry { u8 unk0[0x10]; };
struct ScriptTextLine { u8 unk0[0x24]; };
struct CScriptObjBase;
struct CScriptTextWindow;
struct ScriptResource;
struct CStoryScript {
    u8 state;                  /* 0x00: 1 runs ops, 2 fades out */
    u8 cmdStep;                /* 0x01: step of the running op, start of 0x20 work bytes */
    u8 cmdWork[0x1F];          /* 0x02 */
    u8 cmdLength;              /* 0x21 */
    u8 unk22[0x2];
    f32 fade;                  /* 0x24 */
    f32 fadeStep;              /* 0x28 */
    void **chrs;               /* 0x2C: 22 CScriptChr pointers */
    void **bgs;                /* 0x30 */
    CScriptObjBase *curBg[2];  /* 0x34 */
    void **bgSolids;           /* 0x3C */
    CScriptTextWindow *window; /* 0x40 */
    void *reader;              /* 0x44 */
    ScriptResource *resource;  /* 0x48 */
    VEC3 bgPos;           /* 0x4C */
    VEC3 slotRight;       /* 0x58 */
    VEC3 slotCenter;      /* 0x64 */
    VEC3 slotLeft;        /* 0x70 */
    VEC3 bgInitPos;       /* 0x7C */
    ScriptTextLine *textLines; /* 0x88: two lines */
    void *textData;            /* 0x8C */
    void *bgmHandle;           /* 0x90 */
    ScriptSeEntry seQueue[16]; /* 0x94 */
};
struct StoryNames {
    char placeModel[6]; /* "a7000" */
    char window[6]; /* "evm01" */
    char textNode[7]; /* "Model4" */
};
extern const StoryNames lbl_80254430;
void StoryScript_SetState(CStoryScript *self, s32 state);

static inline void *NewG3dResource(void *data) {
    void *res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, data);
    }
    return res;
}
static inline void *NewModelByName(void *res, const char *name) {
    void *model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorResByName(model, res, name);
    }
    return model;
}
/* an opened model file and the model made from it */
struct ModelFile {
    void *res;
    void *model;
};

/* Finishes the set-up when the files are there: places from the position model, the text window and its lines. */
s32 StoryScript_Setup(CStoryScript *self) {
    ScriptResource_Update(self->resource);
    if (ScriptReader_IsReady(self->reader) == 1 && ScriptResource_IsReady(self->resource) == 1) {
        ModelFile places;
        ModelFile texts;
        VEC3 scale;

        void *data = ScriptResource_GetPosData(self->resource);
        places.res = NewG3dResource(data);
        places.model = NewModelByName(places.res, lbl_80254430.placeModel);
        ResNode place = {NULL};
        const char *names[5] = {"Model0", "Model3", "Model1", "Model2", "Model4"};
        for (s32 i = 0; i < 5; i++) {
            if (Model_FindNode(places.model, names[i], &place)) {
                /* bgPos, slotRight, slotCenter, slotLeft, bgInitPos */
                (&self->bgPos)[i] = ResNode_Ref(&place).translate;
            }
        }
        if (places.model != NULL) {
            Model_dtor(places.model, 1);
        }
        if (places.res != NULL) {
            G3dResource_dtor(places.res, 1);
        }
        self->bgPos.y = 0.0f;

        self->window = (CScriptTextWindow *)CScriptTextWindow_ctor(ScriptResource_GetWindowData(self->resource), lbl_80254430.window);
        CScriptObjBase_SetPos(self->window, &self->bgInitPos);

        texts.res = operator_new(4, 1);
        if (texts.res != NULL) {
            texts.res = G3dResource_ctor(texts.res, ScriptResource_GetPosData(self->resource));
        }
        texts.model = operator_new(0x34, 1);
        if (texts.model != NULL) {
            texts.model = Model_ctorRes(texts.model, texts.res, 0);
        }
        ResNode textNode = {NULL};
        Model_FindNode(texts.model, lbl_80254430.textNode, &textNode);
        TextPaneSet *newPanes = (TextPaneSet *)operator_new(sizeof(TextPaneSet), 1);
        if (newPanes != NULL) {
            newPanes = CTextPaneSet_ctor(newPanes);
        }
        self->textData = newPanes;
        CTextPaneSet_CreateFromNode((TextPaneSet *)self->textData, &textNode);

        if (g_graphics->isWide) {
            scale.x = 0.75f;
            scale.y = scale.z = 1.0f;
        } else {
            scale.x = scale.y = scale.z = 1.0f;
        }
        TextPaneSet *panes = (TextPaneSet *)self->textData;
        s32 x, y, width, height;
        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
        s32 center = (x + width) / 2;
        for (u32 i = 0; i < panes->count; i++) {
            CTextPaneSet_GetPane(panes, i)->pos.x = scale.x * (CTextPaneSet_GetPane(panes, i)->pos.x - center) + center;
            CTextPaneSet_GetPane(panes, i)->scale.x = scale.x * CTextPaneSet_GetPane(panes, i)->scale.x;
        }
        if (texts.model != NULL) {
            Model_dtor(texts.model, 1);
        }
        if (texts.res != NULL) {
            G3dResource_dtor(texts.res, 1);
        }
        self->state = 0;
        StoryScript_SetState(self, 1);
        return 1;
    }
    return 0;
}
}
#pragma cplusplus reset
