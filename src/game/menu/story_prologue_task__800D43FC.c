/* game/menu/story_prologue_task__800D43FC.c: CPrologue_WaitLoad. Belongs to game/menu/story_prologue_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800D43FC size 0x408 tested: builds A_PL1 model and 13 text lines | live: =0: black screen, Exec never runs; on: prologue starts */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 toModel;
    /* 0x08 */ s32 toName;          /* offsets are relative to the node */
    /* 0x0C */ u8 unk0C[0x14];
    /* 0x20 */ Vec3f scale;
    /* 0x2C */ Vec3f rotate;
    /* 0x38 */ Vec3f translate;
    /* 0x44 */ u8 unk44[0x1C];
    /* 0x60 */ s32 toChild;
} ResNodeData;

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267BF0[]; /* "NW4R:Failed assertion !((u32)p & 0x3)" */
extern const char lbl_80267C18[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80268274[]; /* "%s::%s: Object not valid." */
extern const char lbl_80268290[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1508[4]; /* "ref" */
extern const char lbl_803B1824[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1508);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

typedef struct PrologueLine {
    f32 x;                      /* 0x00 */
    f32 y;                      /* 0x04 */
    f32 z;                      /* 0x08 */
    s32 visible;                /* 0x0C */
    const char *text;           /* 0x10 */
} PrologueLine; /* size 0x14 */
typedef struct Prologue {
    void *file;                 /* 0x00 */
    PrologueLine *lines;        /* 0x04 */
    s32 lineCount;              /* 0x08 */
    f32 lineHeight;             /* 0x0C */
    void *background;           /* 0x10 */
    void *res;                  /* 0x14 */
    Vec3f backgroundPos;        /* 0x18 */
    Vec3f textScale;            /* 0x24 */
    CTextPaneSet *panes;        /* 0x30 */
    s32 holdFrames;             /* 0x34 */
    u8 state;                   /* 0x38 */
    s32 fadeAlpha;              /* 0x3C */
    s32 unk40;                  /* 0x40 */
    u32 bgmHandle;              /* 0x44 */
} Prologue;
typedef struct LineText {
    s32 file;
    s32 group;
    s32 index;
    s32 visible;
} LineText;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
typedef struct PrologueNames {
    char texture[6];            /* "A_PL1" */
    char background[6];         /* "A4000" */
    char layout[7];             /* "Model0" */
} PrologueNames;
extern const PrologueNames lbl_802577F0;
extern Graphics *g_graphics;
extern void *gTextData;
extern void *g_sceneManager;
extern void *gFontMgr;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *self, s32 soundId, u32 *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
void CPrologueFile_Update(void *self);
s32 CPrologueFile_IsLoaded(void *self);
void *CPrologueFile_GetData(void *self);
s32 TextData_IsReady(void *self);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_dtor(void *self, s32 flag);
void Model_BindTexture(void *model, void **texture);
void Model_ClearOutlineIds(void *self);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
CTextPaneSet *CTextPaneSet_ctor(void *self);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
f32 FontMgr_GetLineHeight(void *self, s32 font, s32 size);

static inline void *G3dResource_New(Prologue *self) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, CPrologueFile_GetData(self->file));
    }
    return res;
}

/* Waits for the files of the story prologue and then builds the screen: background picture, text pane, 13 text
 * lines and music. Returns 1 when everything is ready, 0 while loading. */
s32 CPrologue_WaitLoad(Prologue *self) {
    void *textData = gTextData;

    CPrologueFile_Update(self->file);
    if (CPrologueFile_IsLoaded(self->file) && TextData_IsReady(textData)) {
        /* text numbers of the 13 paragraphs */
        LineText lineTexts[13] = {
            {900, 0, 9000, 1},
            {900, 0, 9367, 1},
            {900, 0, 9368, 1},
            {900, 0, 9369, 1},
            {900, 0, 9370, 1},
            {900, 0, 9371, 1},
            {900, 0, 9372, 1},
            {900, 0, 9373, 1},
            {900, 0, 9374, 1},
            {900, 0, 9375, 1},
            {900, 0, 9376, 1},
            {900, 0, 9377, 1},
            {900, 0, 9378, 1},
        };
        s32 x;
        s32 y;
        s32 width;
        s32 height;
        void *texture;
        ResNode node;
        void *layout;
        const char *layoutName;
        CTextPane *pane;
        const char *name;
        u32 i;
        s32 line;

        self->lineCount = 13;
        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);
        name = lbl_802577F0.texture;
        /* background picture */
        self->res = G3dResource_New(self);
        texture = G3dResource_GetResTexByName(self->res, name);
        {
            const char *modelName = lbl_802577F0.texture;
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, modelName);
            }
            self->background = model;
        }
        Model_BindTexture(self->background, &texture);
        Model_ClearOutlineIds(self->background);
        /* the layout model is only needed for a moment, to read positions from its nodes */
        layoutName = lbl_802577F0.background;
        layout = operator_new(0x34, 1);
        if (layout != NULL) {
            layout = Model_ctorResByName(layout, self->res, layoutName);
        }
        node = NULL;
        if (Model_FindNode(layout, lbl_802577F0.layout, &node)) {
            ResNode_GetTranslate(&node, &self->backgroundPos);
        }
        {
            void *panes = operator_new(sizeof(CTextPaneSet), 1);

            if (panes != NULL) {
                panes = CTextPaneSet_ctor(panes);
            }
            self->panes = (CTextPaneSet *)panes;
        }
        CTextPaneSet_CreateFromNode(self->panes, &node);
        /* on a 4:3 screen the text may be 1.25 times as wide */
        if (!g_graphics->isWide) {
            for (i = 0; i < self->panes->count; i++) {
                CTextPaneSet_GetPane(self->panes, i)->scale.x = 1.25f * CTextPaneSet_GetPane(self->panes, i)->scale.x;
            }
        }
        if (layout != NULL) {
            Model_dtor(layout, 1);
        }
        self->lineHeight = FontMgr_GetLineHeight(gFontMgr, 1, 0);
        pane = CTextPaneSet_GetPane(self->panes, 0);
        /* the text starts at the lower edge of the screen */
        pane->pos.z = height;
        /* one entry for each paragraph; the real distance is set while drawing */
        self->lines = (PrologueLine *)operator_new_array(self->lineCount * sizeof(PrologueLine), 1);
        for (line = 0; line < self->lineCount; line++) {
            self->lines[line].x = pane->pos.x;
            self->lines[line].z = pane->pos.z + line * 480;
            self->lines[line].y = pane->pos.y;
            self->lines[line].visible = 1;
            self->lines[line].text = TextData_GetText(textData, lineTexts[line].file, lineTexts[line].group, lineTexts[line].index);
        }
        /* prologue music */
        SoundManager_Play(gSoundManager, 8, &self->bgmHandle, 0, 0, lbl_803B2FA8, 1.0f);
        /* the background picture is squeezed on a wide screen */
        if (g_graphics->isWide) {
            self->textScale.x = 0.75f;
            self->textScale.y = self->textScale.z = 1.0f;
        } else {
            self->textScale.x = self->textScale.y = self->textScale.z = 1.0f;
        }
        self->unk40 = 0;
        if (self->state != 0) {
            self->state = 0;
        }
        return 1;
    }
    return 0;
}
