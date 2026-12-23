/* game/story/menu_menudialogok.c  0x800A9D4C-0x800AA7BC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *CButtonGuide_dtor(s32 *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void MenuDialogOk_Update(void);
void MenuDialogOk_ctor(void);
void *MenuDialogOk_dtor(void *self, s32 flag);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800A9D4C size 0x4 likely: called right after new; class name invented | live: ran only where expected */
void MenuDialogOk_ctor(void) {

}

/* 800A9D50 size 0x100 tested: frees models, anims and resource file; class name invented | live: deleted once with its owner, same address */
/* Destructor of the one-button dialog. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *MenuDialogOk_dtor(void *self, s32 flag) {
    void *animSlot;
    void *modelSlot;
    void *anim;
    void *layoutModel;
    void *model;
    s32 j;
    s32 i;
    s32 *guide;
    s32 *resource;

    if (self != NULL) {
        /* Free 3 models at +0 and models that only gave the layout at +C. */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0xC);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0xC) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 3);
        /* Free 6 animations at +18. */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x18);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x18) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 6);
        /* Then the layout file at +30, the button guide at +E4. */
        resource = M2C_FIELD(self, s32 **, 0x30);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x30) = NULL;
        }
        guide = M2C_FIELD(self, s32 **, 0xE4);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0xE4) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800A9E50 size 0x628 tested: loads brres models/anims and layout nodes; class name invented | live: Start off: the dialog is not visible although Load ran */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#pragma pool_strings on
#pragma cplusplus on
extern "C" {
/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 toModel;
    /* 0x08 */ s32 toName;          /* offsets are relative to the node */
    /* 0x0C */ u8 unk0C[0x14];
    /* 0x20 */ StoryVec3 scale;
    /* 0x2C */ StoryVec3 rotate;
    /* 0x38 */ StoryVec3 translate;
    /* 0x44 */ u8 unk44[0x1C];
    /* 0x60 */ s32 toChild;
    /* 0x64 */ s32 toNext;
} ResNodeData;

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267BF0[]; /* "NW4R:Failed assertion !((u32)p & 0x3)" */
extern const char lbl_80267C18[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80268274[]; /* "%s::%s: Object not valid." */
extern const char lbl_80268290[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1350[4]; /* "ref" */
extern const char lbl_803B1354[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

/* Gives the node data and reports an error when there is none. */
static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1350);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1354);
    }
    return *self;
}

/* Sets the pointer; it must be divisible by 4. */
static inline void ResNode_Init(ResNode *self, void *data) {
    *self = (ResNode)data;
    if (((u32)data & 3) != 0) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C18, 0x2C, lbl_80267BF0);
    }
}

/* First child, next node of the same parent, name and place of a node. An offset of 0 means there is none. */
static inline void ResNode_GetChild(ResNode *self, ResNode *child) {
    ResNodeData *data = ResNode_constRef(self);

    if (data->toChild != 0) {
        ResNode_Init(child, (u8 *)data + data->toChild);
    } else {
        ResNode_Init(child, NULL);
    }
}

static inline void ResNode_GetNext(ResNode *self, ResNode *next) {
    ResNodeData *data = ResNode_constRef(self);

    if (data->toNext != 0) {
        ResNode_Init(next, (u8 *)data + data->toNext);
    } else {
        ResNode_Init(next, NULL);
    }
}

static inline ResNode ResNode_NextOf(const ResNode *self) {
    ResNodeData *data = ResNode_constRef(self);
    ResNode next;

    if (data->toNext != 0) {
        ResNode_Init(&next, (u8 *)data + data->toNext);
    } else {
        ResNode_Init(&next, NULL);
    }
    return next;
}

static inline const char *ResNode_GetName(ResNode *self) {
    ResNodeData *data = ResNode_ref(self);

    if (data->toName != 0) {
        return (const char *)data + data->toName;
    }
    return NULL;
}

static inline void ResNode_GetTranslate(ResNode *self, StoryVec3 *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

static inline void ResNode_GetScale(ResNode *self, StoryVec3 *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->scale.x;
    out->y = data->scale.y;
    out->z = data->scale.z;
}

typedef struct CButtonGuide CButtonGuide;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide; /* 0x18 */
} Graphics;
typedef struct MenuDialogOk {
    void *models[3]; /* 0x000 */
    void *layoutModels[3]; /* 0x00C: scene model whose nodes hold the places */
    void *anims[6]; /* 0x018 */
    void *res; /* 0x030 */
    StoryVec3 modelPos[3]; /* 0x034 */
    u8 unk58[0x14];
    s32 ready; /* 0x06C */
    StoryVec3 textPos[3]; /* 0x070 */
    StoryVec3 textSize[3]; /* 0x094 */
    s32 fontSize[3]; /* 0x0B8 */
    s32 textAlign[3]; /* 0x0C4 */
    u8 unkD0[0x14];
    CButtonGuide *buttonGuide; /* 0x0E4 */
    f32 wideScale; /* 0x0E8: 0.75 on a wide screen */
} MenuDialogOk;
/* The animations, the models and the nodes that hold their places. m45 is the button,
 * m44 the window with two texts, btn1b the button help. */
static s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
static char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
static char sModelName[3][0x10] = {"m45", "m44", "btn1b"};
static char sNodeName[3][0x10] = {"Model1", "Model2", "BtnHelp"};
extern Graphics *g_graphics;
extern void *gLayoutText;
void *operator_new(u32 size, s32 heap);
void *MenuData_GetFile(void *menuData, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *model, void **texture);
void Model_ClearOutlineIds(void *model);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void LayoutText_ParseName(void *self, const char *name, s32 *fontSize, s32 *align);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void Model_SetZTest(void *model, s32 enabled);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const StoryVec3 *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);

/* Loads the models and animations of the dialog with one button. The places of the models and texts come from the
 * nodes of a layout model; on a wide screen they are moved together to 75 percent.
 * Not finished: four pointers that move through the arrays must be in registers r16 to r19 and are in r28 to
 * r31. */
void MenuDialogOk_Load(MenuDialogOk *self, void *menuData) {
    s32 count;
    void *texture;
    void *res;
    struct { s32 isWide; } w; w.isWide = 0;
    void *guide;
    void *file;

    /* The picture is stretched on a wide screen, so everything is made narrower. */
    self->wideScale = 1.0f;
    if (g_graphics->isWide != 0) {
        w.isWide = 1;
        self->wideScale = 0.75f;
    }
    self->ready = 0;
    /* Open the model file of the menu and get its texture. */
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    texture = G3dResource_GetResTexByName(res, "main01_06");
    count = 0;
    struct { s32 i; } n;
    for (n.i = 0; n.i < 3; n.i++) {
        void *model = operator_new(0x34, 1);
        ResNode node;

        /* The visible model. */
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[n.i]);
        }
        self->models[n.i] = model;
        Model_BindTexture(self->models[n.i], &texture);
        Model_SetZTest(self->models[n.i], 1);
        Model_ClearOutlineIds(self->models[n.i]);
        /* The layout model "z1200"; the node with the fitting name holds the place. */
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "z1200");
        }
        self->layoutModels[n.i] = model;
        node = NULL;
        if (Model_FindNode(self->layoutModels[n.i], sNodeName[n.i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[n.i]);
            /* 320 is the middle of the 640 wide screen. */
            if (w.isWide != 0) {
                self->modelPos[n.i].x = self->wideScale * (self->modelPos[n.i].x - 320.0f) + 320.0f;
            }
            /* The first two nodes have children that hold the places of texts. The third is the button help. */
            if (n.i != 2) {
                ResNode child;

                ResNode_GetChild(&node, &child);
                if (child != NULL) {
                    const char *name = ResNode_GetName(&child);
                    char text[0x40];

                    memset(text, 0, 0x40);
                    memcpy(text, name, 0x40);
                    /* The place of the text counts from the model. Its name holds the font size and the alignment. */
                    if (name != NULL) {
                        ResNode_GetTranslate(&child, &self->textPos[count]);
                        ResNode_GetScale(&child, &self->textSize[count]);
                        self->textPos[count].x = self->wideScale * self->textPos[count].x + self->modelPos[n.i].x;
                        self->textPos[count].z = self->modelPos[n.i].z + self->textPos[count].z;
                        self->textPos[count].y = (self->textPos[count].y + self->modelPos[n.i].y - 20.0f) / 50.0f;
                        LayoutText_ParseName(gLayoutText, text, &self->fontSize[count], &self->textAlign[count]);
                        if (w.isWide != 0) {
                            self->textSize[count].x *= self->wideScale;
                        }
                        count++;
                        /* The second model has a second text in the next node. Its y does not use the y of the node. */
                        if (n.i == 1) {
                            child = ResNode_NextOf(&child);
                            if (child != NULL) {
                                const char *name = ResNode_GetName(&child);
                                char text[0x40];

                                memset(text, 0, 0x40);
                                memcpy(text, name, 0x40);
                                if (name != NULL) {
                                    ResNode_GetTranslate(&child, &self->textPos[count]);
                                    ResNode_GetScale(&child, &self->textSize[count]);
                                    self->textPos[count].x = self->wideScale * self->textPos[count].x + self->modelPos[1].x;
                                    self->textPos[count].z = self->modelPos[1].z + self->textPos[count].z;
                                    self->textPos[count].y = (self->modelPos[1].y - 20.0f) / 50.0f;
                                    LayoutText_ParseName(gLayoutText, text, &self->fontSize[count], &self->textAlign[count]);
                                    if (w.isWide != 0) {
                                        self->textSize[count].x *= self->wideScale;
                                    }
                                    count++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    /* Six animations, all for the first model. */
    for (s32 i = 0; i < 1; i++) {
        for (s32 j = 0; j < 6; j++) {
            s32 index = j + i * 6;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[i], sAnmKind[j], sAnmName[j], 1);
            }
            self->anims[index] = anm;
        }
    }
    /* The button help, at the place of the third node. */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 4, menuData);
    }
    self->buttonGuide = (CButtonGuide *)guide;
    CButtonGuide_SetPos(self->buttonGuide, &self->modelPos[2]);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->isWide);
}
}
#pragma cplusplus reset
#endif

/* 800AA478 size 0x108 tested: binds texts by message id and starts the open anims; class name invented | live: Start off: the dialog is not visible although Load ran */
extern void *gTextData;
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
extern s32 lbl_803B1358[1];
extern s32 lbl_803B135C[1];
extern s32 lbl_803B1360[1];
void Anm_SetFrame(void *anm, f32 frame);
void *memset(void *dst, s32 value, u32 size);

typedef struct AnmObj {
    u8 unk0[0x20];
    s32 lastFrame; /* 0x20 */
} AnmObj;

typedef struct MenuDialogOk {
    void *models[6];
    AnmObj *anims[18];   /* 0x18: 6 per button */
    s32 buttonState[1];  /* 0x60 */
    s32 cursor;          /* 0x64 */
    u8 visible;          /* 0x68 */
    s32 ready;           /* 0x6C */
    u8 unk70[0x60];
    void *texts[3];      /* 0xD0 */
    u8 unkDC;            /* 0xDC */
    void *message;       /* 0xE0 */
} MenuDialogOk;
void MenuDialogOk_SetButtonState(MenuDialogOk *self, s32 button, s32 state);

/* Brings the one-button dialog to its starting state: button selected, animations at their end, standard texts
 * loaded, button visible. */
void MenuDialogOk_Start(MenuDialogOk *self) {
    s32 i;

    memset(self->texts, 0, sizeof(self->texts));
    self->unkDC = 0;
    for (i = 0; i < 1; i++) {
        /* All buttons start idle (1). */
        self->buttonState[i] = 1;
        MenuDialogOk_SetButtonState(self, i, 1);
    }
    /* There is only one button, so it is selected at once. */
    self->cursor = 0;
    MenuDialogOk_SetButtonState(self, self->cursor, 0);
    for (i = 0; i < 6; i++) {
        /* Jump to the last frame, so no change of state is seen when the screen opens. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
    if (gTextData != NULL) {
        for (i = 0; i < 1; i++) {
            /* Look up the texts: file, group and index come from three tables. */
            self->texts[i] = TextData_GetText(gTextData, lbl_803B1358[i], lbl_803B135C[i], lbl_803B1360[i]);
        }
    }
    self->visible = 1;
    /* The text of the button. MenuDialogOk_SetMessage does not change it; it sets +D4. */
    self->message = self->texts[0];
    self->ready = 1;
}

/* 800AA580 size 0x4 likely: per-frame step called by the ctrl; class name invented | live: ran only where expected */
void MenuDialogOk_Update(void) {

}

/* 800AA584 size 0x238 tested: draws the models, then texts, button guide; class name invented | live: off: dialog vanishes, page behind it visible */
extern void *gFontMgr;

typedef struct OkDialog {
    void *models[13]; /* 0x000 */
    StoryVec3 modelPos[3]; /* 0x034 */
    u8 unk58[0x10];
    u8 showTitle; /* 0x068 */
    u8 unk69[0x3];
    s32 ready; /* 0x06C */
    StoryVec3 textPos[3]; /* 0x070 */
    StoryVec3 textSize[3]; /* 0x094 */
    s32 fontSize[3]; /* 0x0B8 */
    s32 textAlign[3]; /* 0x0C4: 0 left, 2 centre */
    const char *texts[4]; /* 0x0D0 */
    const char *title; /* 0x0E0 */
    void *buttonGuide; /* 0x0E4 */
    f32 wideScale; /* 0x0E8 */
} OkDialog;

#pragma cplusplus on
extern "C" {
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_Scale(void *mtx, StoryVec3 *scale);
void Mtx34_dtor(void *mtx, s32 flag);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *drawScale);
f32 FontMgr_AddText(void *self, s32 wrap, f32 x, f32 y, f32 z, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAlignedZ(void *self, s32 wrap, f32 left, f32 y, f32 z, f32 right, f32 width, u32 color, s32 fontKind, const char *text);
void CButtonGuide_Draw(void *guide);

/* Draws the one-button dialog: models first, then the texts, then the button guide. showButton only
 * switches the button guide on; the button itself depends on +68. */
void MenuDialogOk_Draw(OkDialog *self, void *layer, s32 showButton) {
    if (self->ready) {
        for (s32 i = 0; i < 3; i++) {
            /* Model 0 is the button, 1 the window and 2 the button help; 0 and 2 can be off. */
            u32 visible = 1;

            if (i == 0) {
                visible = self->showTitle;
            } else if (i == 2) {
                visible = showButton;
            }
            if (visible == 1) {
                f32 mtx[3][4];
                StoryVec3 scale;

                Mtx34_ctor(mtx);
                /* Put the model in place and narrow it for a 16:9 picture. */
                Mtx34_SetTrans(mtx, &self->modelPos[i]);
                /* The window itself is not narrowed on a 16:9 picture. */
                if (i != 1) {
                    scale.x = self->wideScale;
                    scale.y = 1.0f;
                    scale.z = 1.0f;
                    Mtx34_Scale(mtx, &scale);
                }
                /* Model 2 only marks a place; the button guide draws there. */
                if (i != 2) {
                    Model_DrawMtx(self->models[i], layer, mtx, NULL);
                }
                Mtx34_dtor(mtx, -1);
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (i == 0) {
            /* Text 0 is the text of the button (+E0). */
            if (self->showTitle && self->title != NULL) {
                if (self->textAlign[i] == 0) {
                    FontMgr_AddText(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textPos[i].y, self->textSize[i].x, -1,
                                    self->fontSize[i], self->title);
                } else if (self->textAlign[i] == 2) {
                    f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;

                    FontMgr_PrintAlignedZ(gFontMgr, 1, left, self->textPos[i].z, self->textPos[i].y, left + self->textSize[i].x,
                                          self->textSize[i].x, -1, self->fontSize[i], self->title);
                }
            }
        /* The other texts. The left-aligned case looks at the alignment of the text before (i - 1). */
        } else if (self->texts[i] != NULL) {
            if (self->textAlign[i - 1] == 0) {
                FontMgr_AddText(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textPos[i].y, self->textSize[i].x, -1,
                                self->fontSize[i], self->texts[i]);
            } else if (self->textAlign[i] == 2) {
                f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;

                FontMgr_PrintAlignedZ(gFontMgr, 1, left, self->textPos[i].z, self->textPos[i].y, left + self->textSize[i].x,
                                      self->textSize[i].x, -1, self->fontSize[i], self->texts[i]);
            }
        }
    }
    if (showButton) {
        CButtonGuide_Draw(self->buttonGuide);
    }
}
}
#pragma cplusplus reset
