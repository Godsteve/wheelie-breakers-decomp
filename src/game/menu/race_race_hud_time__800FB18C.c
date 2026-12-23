/* game/menu/race_race_hud_time__800FB18C.c: RaceTimeHud_Create. Belongs to game/menu/race_race_hud_time.c, kept apart because its declarations differ from its neighbours'. */
/* 800FB18C size 0x6B8 proven: j01_01 layout only for mode 3, texts Lap Time, Total Time, Fastest Time, New Record */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" {
typedef struct HudText {
    s32 file;
    s32 group;
    s32 index;
} HudText;

typedef struct RaceFiles {
    u8 unk0[0x72C];
    s32 mode;                   /* 0x72C 3: the mode with lap times */
} RaceFiles;

typedef struct ResNodeData ResNodeData;
typedef ResNodeData *ResNode;

/* the lap, total and fastest times */
typedef struct RaceTimeHud {
    void *modelFile;            /* 0x00 own copy */
    void *resource;             /* 0x04 */
    void *model;                /* 0x08 */
    void *anms[2];              /* 0x0C */
    s32 isLoaded;               /* 0x14 */
    s32 unk18;
    s32 fadeState;              /* 0x1C */
    u32 lapColor[3];            /* 0x20 */
    u32 totalColor;             /* 0x2C */
    f32 center;                 /* 0x30 */
    f32 fadeFrame;              /* 0x34 */
    u32 fadeColor;              /* 0x38 */
    char lapText[3][0x20];      /* 0x3C */
    char totalText[0x20];       /* 0x9C */
    char fastestLapText[0x20];  /* 0xBC */
    char fastestTotalText[0x20]; /* 0xDC */
    const char *texts[9];       /* 0xFC; 5 to 7 are the labels of the laps */
    Vec3f scale;                /* 0x120 */
    CTextPaneSet *panes;        /* 0x12C */
} RaceTimeHud;

extern Vec3f gRaceHudScale;
extern s32 gRaceHudWideOffset;
extern void *g_sceneManager;
extern void *gTextData;
void *RaceResource_GetRaceGuiFile(RaceFiles *self, s32 file);
u32 RaceResource_GetRaceGuiFileSize(RaceFiles *self, s32 file);
void *RaceResource_GetRaceGuiTexture(RaceFiles *self);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
void *G3dResource_ctor(void *self, void *file);
void *Model_ctorFile(void *self, void *file, s32 number);
void *Model_dtor(void *self, s32 mode);
void Model_BindAllTextures(void *self, void *resource);
void Model_ClearOutlineIds(void *self);
s32 Model_FindNode(void *self, const char *name, ResNode *out);
void *Anm_ctorName(void *self, void *resource, void *model, s32 type, const char *name, s32 loop);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);

static inline void RaceTimeHud_SetScale(RaceTimeHud *self, Vec3f scale) {
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
}

/* Loads the display with lap times and total time. It is only made in race mode 3; in all other modes it is
 * marked as not loaded and stays hidden. files gives access to the race GUI files. */
void RaceTimeHud_Create(RaceTimeHud *self, RaceFiles *files) {
    RaceTimeHud_SetScale(self, gRaceHudScale);
    /* only mode 3 shows this display */
    if (files->mode == 3) {
        void *textData = gTextData;
        s32 anmTypes[2] = {0, 2};
        char anmNames[2][16] = {"j01_01", "j01_01"};
        char nodeName[16] = "Model1";
        /* text ids (file, group, index); 5-7 are the labels of the three laps, 8 the note about a new record */
        HudText textIds[9] = {
            {20, 0, 1531}, {20, 0, 1525}, {20, 0, 1468},
            {20, 0, 1753}, {20, 0, 1758},
            {20, 0, 1324}, {20, 0, 1325}, {20, 0, 1326},
            {20, 0, 7962},
        };

        /* GUI file 78 holds the animations */
        void *file = RaceResource_GetRaceGuiFile(files, 78);
        void *resource = operator_new(4, 1);
        if (resource != NULL) {
            resource = G3dResource_ctor(resource, file);
        }
        self->resource = resource;

        /* GUI file 10 is the model; the display works with its own copy */
        file = RaceResource_GetRaceGuiFile(files, 10);
        u32 size = RaceResource_GetRaceGuiFileSize(files, 10);
        self->modelFile = operator_new_array(size, 1);
        memcpy(self->modelFile, file, size);
        void *model = operator_new(0x34, 0);
        if (model != NULL) {
            model = Model_ctorFile(model, self->modelFile, 0);
        }
        self->model = model;
        Model_BindAllTextures(self->model, RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->model);
        for (s32 i = 0; i < 2; i++) {
            void *anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->resource, self->model, anmTypes[i], anmNames[i], 1);
            }
            self->anms[i] = anm;
        }
        /* text panes */
        CTextPaneSet *panes = (CTextPaneSet *)operator_new(0x14, 1);
        if (panes != NULL) {
            panes = CTextPaneSet_ctor(panes);
        }
        self->panes = panes;

        s32 x;
        s32 y;
        s32 width;
        s32 height;
        /* middle of the screen, used for the wide screen correction */
        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);
        void *layout;
        void *layoutFile;
        s32 offset;
        s32 center = (x + width) / 2;

        /* this model (GUI file 79) only gives the places of the texts */
        layoutFile = RaceResource_GetRaceGuiFile(files, 79);
        layout = operator_new(0x34, 1);
        if (layout != NULL) {
            layout = Model_ctorFile(layout, layoutFile, 0);
        }
        ResNode node = NULL;
        if (Model_FindNode(layout, nodeName, &node)) {
            CTextPaneSet_CreateFromNode(self->panes, &node);
            /* scale around the middle and shift by the wide screen offset */
            self->panes->pos.x = self->scale.x * (self->panes->pos.x - (f32)center) + (f32)(center - gRaceHudWideOffset);
            for (u32 i = 0; i < self->panes->count; i++) {
                offset = gRaceHudWideOffset;

                CTextPaneSet_GetPane(self->panes, i)->pos.x =
                    (f32)(center - offset) + self->scale.x * (CTextPaneSet_GetPane(self->panes, i)->pos.x - (f32)center);
            }
        }
        if (layout != NULL) {
            Model_dtor(layout, 1);
        }
        /* keep the texts for drawing */
        self->center = center;
        self->texts[0] = TextData_GetText(textData, textIds[0].file, textIds[0].group, textIds[0].index);
        self->texts[1] = TextData_GetText(textData, textIds[1].file, textIds[1].group, textIds[1].index);
        self->texts[2] = TextData_GetText(textData, textIds[2].file, textIds[2].group, textIds[2].index);
        self->texts[3] = TextData_GetText(textData, textIds[3].file, textIds[3].group, textIds[3].index);
        self->texts[4] = TextData_GetText(textData, textIds[4].file, textIds[4].group, textIds[4].index);
        self->texts[5] = TextData_GetText(textData, textIds[5].file, textIds[5].group, textIds[5].index);
        self->texts[6] = TextData_GetText(textData, textIds[6].file, textIds[6].group, textIds[6].index);
        self->texts[7] = TextData_GetText(textData, textIds[7].file, textIds[7].group, textIds[7].index);
        self->texts[8] = TextData_GetText(textData, textIds[8].file, textIds[8].group, textIds[8].index);
        self->isLoaded = 1;
    } else {
        self->isLoaded = 0;
    }
}
}
#pragma cplusplus reset
