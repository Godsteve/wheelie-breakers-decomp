/* game/menu/race_race_hud_cleared.c  0x80108158-0x80108500. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void RaceClearedHud_Reset(void);
void RaceClearedHud_Start(void *arg0);
s32 RaceClearedHud_ctor(void *arg0);
void *RaceClearedHud_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 80108158 size 0x14 proven: clears */
s32 RaceClearedHud_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    return (s32) arg0;
}

/* 8010816C size 0x88 proven: frees model and panes */
void *RaceClearedHud_dtor(void *arg0, s32 arg1) {
    CTextPaneSet *temp_r3_2;
    void *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 8);
        if (temp_r3 != NULL) {
            Model_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 8) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, CTextPaneSet **, 0x14);
        if (temp_r3_2 != NULL) {
            CTextPaneSet_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, CTextPaneSet **, 0x14) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 801081F4 size 0x2FC proven: only for mode 2 (tutorial), text 16.0.1405 "Cleared" */
#pragma push
#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" {
typedef struct TextPane {
    Vec3f pos;
} TextPane;

typedef struct TextPaneSet {
    TextPane first;
    TextPane *panes;
    u32 count;                  /* 0x10 */
} TextPaneSet;

typedef struct HudRace {
    u8 unk0[0x72C];
    s32 mode;                   /* 0x72C 2: tutorial */
} HudRace;

typedef struct HudText {
    s32 file;
    s32 group;
    s32 index;
} HudText;

extern Vec3f gRaceHudScale;
extern void *gTextData;
extern void *g_sceneManager;
void *operator_new(u32 size, s32 heap);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 mode);
s32 Model_FindNode(void *self, const char *name, void **node);
void Model_BindAllTextures(void *self, void *res);
void Model_ClearOutlineIds(void *self);
void Model_SetZTest(void *self, s32 enabled);
TextPaneSet *CTextPaneSet_ctor(TextPaneSet *self);
void CTextPaneSet_CreateFromNode(TextPaneSet *self, void **node);
TextPane *CTextPaneSet_GetPane(TextPaneSet *self, u32 index);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
void *RaceResource_GetRaceGuiFile(HudRace *race, s32 file);
void *RaceResource_GetRaceGuiTexture(HudRace *race);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);

typedef struct RaceClearedHud {
    s32 isActive;
    s32 state;                  /* 0 hidden, 1 shown, 2 finished */
    void *model;                /* 0x08 */
    f32 timer;
    const char *text;           /* 0x10 */
    TextPaneSet *panes;
    Vec3f scale;                /* 0x18 */
} RaceClearedHud;

static inline void RaceClearedHud_SetScale(RaceClearedHud *self, Vec3f scale) {
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
}

/* Loads the "Cleared" picture that can appear in a race. It is only made in race mode 2; in all other modes the
 * display stays off. race gives access to the race GUI files. */
void RaceClearedHud_Create(RaceClearedHud *self, HudRace *race) {
    RaceClearedHud_SetScale(self, gRaceHudScale);
    /* only mode 2 shows this picture */
    if (race->mode == 2) {
        void *textData = gTextData;
        char nodeName[16] = "Model1";
        HudText textId = {16, 0, 1405};
        /* GUI file 14 is the picture */
        void *modelFile = RaceResource_GetRaceGuiFile(race, 0xE);
        void *model = operator_new(0x34, 0);
        if (model != NULL) {
            model = Model_ctorFile(model, modelFile, 0);
        }
        self->model = model;
        Model_BindAllTextures(self->model, RaceResource_GetRaceGuiTexture(race));
        Model_ClearOutlineIds(self->model);
        Model_SetZTest(self->model, 1);

        /* text pane */
        TextPaneSet *panes = (TextPaneSet *)operator_new(0x14, 1);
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
        void *file;
        s32 centerX = (x + width) / 2;

        /* the layout model (GUI file 93) only gives the place of the text */
        file = RaceResource_GetRaceGuiFile(race, 0x5D);
        layout = operator_new(0x34, 1);
        if (layout != NULL) {
            layout = Model_ctorFile(layout, file, 0);
        }
        void *node = NULL;
        if (Model_FindNode(layout, nodeName, &node)) {
            CTextPaneSet_CreateFromNode(self->panes, &node);
            for (u32 i = 0; i < self->panes->count; i++) {
                CTextPaneSet_GetPane(self->panes, i)->pos.x =
                    (f32)centerX + self->scale.x * (CTextPaneSet_GetPane(self->panes, i)->pos.x - (f32)centerX);
            }
        }
        if (layout != NULL) {
            Model_dtor(layout, 1);
        }
        self->text = TextData_GetText(textData, textId.file, textId.group, textId.index);
        self->isActive = 1;
    } else {
        self->isActive = 0;
    }
}
}
#pragma cplusplus reset
#pragma pop

/* 801084F0 size 0x4 guess: empty | live: ran only where expected */
void RaceClearedHud_Reset(void) {

}

/* 801084F4 size 0xC likely: clears active flag | live: ran only where expected */
void RaceClearedHud_Start(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
}
