/* game/menu/race_race_hud_title__800E4A50.c: RaceTitleHud_Create. Belongs to game/menu/race_race_hud_title.c, kept apart because its declarations differ from its neighbours'. */
/* 800E4A50 size 0x39C tested: one model chosen by resource mode, node Model1 panes | live: off while the race loads: the intro flight shows no lines and no texts (course, rule, match name) */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

typedef struct TextPaneSet {
    /* 0x00 */ VEC3 pos;
    /* 0x0C */ CTextPane *panes;
    /* 0x10 */ u32 count;
} TextPaneSet; /* size 0x14 */

typedef struct ResNodeData {
    /* 0x00 */ u8 unk0[0x38];
    /* 0x38 */ Vec3f translate;
} ResNodeData;

typedef struct RaceResource {
    /* 0x000 */ u8 unk0[0x72C];
    /* 0x72C */ s32 gameMode; /* RaceSetup 0x00 */
    /* 0x730 */ s32 raceKind;
} RaceResource;

typedef struct RaceTitleHud {
    /* 0x00 */ void *model;
    /* 0x04 */ s32 rule;
    /* 0x08 */ s32 visible;
    /* 0x0C */ s32 enabled;
    /* 0x10 */ VEC3 pos;
    /* 0x1C */ VEC3 scale;
    /* 0x28 */ const char *courseName;
    /* 0x2C */ const char *ruleText;
    /* 0x30 */ const char *raceName;
    /* 0x34 */ TextPaneSet *panes;
} RaceTitleHud;

extern "C" {
extern void *g_sceneManager;
extern const VEC3 gRaceHudScale;
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B15E0[4]; /* "ref" */

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void LayoutText_CreateInstance(void);
void *RaceResource_GetRaceGuiFile(RaceResource *self, s32 index);
void *RaceResource_GetRaceGuiTexture(RaceResource *self);
void *operator_new(u32 size, s32 heap);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 flag);
void Model_BindAllTextures(void *self, void *res);
void Model_ClearOutlineIds(void *self);
TextPaneSet *CTextPaneSet_ctor(void *self);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);
s32 Model_FindNode(void *self, const char *name, struct ResNode *node);
void CTextPaneSet_CreateFromNode(TextPaneSet *self, struct ResNode *node);
CTextPane *CTextPaneSet_GetPane(TextPaneSet *self, s32 index);
}

/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
struct ResNode {
    ResNodeData *data;

    ResNode(ResNodeData *p) : data(p) {}

    ResNodeData &ref() {
        if (data == NULL) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B15E0);
        }
        return *data;
    }
};

static inline void *NewModel(void *file) {
    void *model = operator_new(0x34, 1);

    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    return model;
}
extern "C" {
/* Creates the title shown before a race: chooses the rule from the kind of race, loads the model and reads the
 * places of the texts from a layout. rule: 0 story, 1 Grand Prix, 2 Grand Prix Survival, 3 matchup, 4 matchup
 * Survival, 5 test ride. */
void RaceTitleHud_Create(RaceTitleHud *self, RaceResource *resource) {
    char nodeName[16] = "Model1";

    /* raceKind 0 story, 1 Grand Prix, 2 matchup; gameMode not 0 means Survival */
    switch (resource->raceKind) {
    case 0:
        self->rule = 0;
        break;
    case 1:
        if (resource->gameMode == 0) {
            self->rule = 1;
        } else {
            self->rule = 2;
        }
        break;
    case 2:
        if (resource->gameMode == 0) {
            self->rule = 3;
        } else {
            self->rule = 4;
        }
        break;
    default:
        self->rule = 5;
        break;
    }
    LayoutText_CreateInstance();

    /* title model from file 14 of the race HUD archive */
    void *model = NewModel(RaceResource_GetRaceGuiFile(resource, 14));
    self->model = model;
    Model_BindAllTextures(self->model, RaceResource_GetRaceGuiTexture(resource));
    Model_ClearOutlineIds(self->model);

    /* text panes for race, course and rule */
    void *panes = operator_new(sizeof(TextPaneSet), 1);

    if (panes != NULL) {
        panes = CTextPaneSet_ctor(panes);
    }
    self->panes = (TextPaneSet *)panes;

    VEC3 scale = gRaceHudScale;
    self->scale = scale;
    s32 x, y, width, height;
    void *file;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    /* file 74 is only a layout: read the places from its node */
    s32 centerX = (x + width) / 2;
    file = RaceResource_GetRaceGuiFile(resource, 74);
    model = NewModel(file);

    ResNode node(NULL);

    if (Model_FindNode(model, nodeName, &node)) {
        ResNodeData &data = node.ref();

        self->pos.x = data.translate.x;
        self->pos.y = data.translate.y;
        self->pos.z = data.translate.z;
        CTextPaneSet_CreateFromNode(self->panes, &node);
        /* on a wide screen everything moves towards the middle */
        self->panes->pos.x = self->scale.x * (self->panes->pos.x - centerX) + centerX;
        for (s32 i = 0; i < self->panes->count; i++) {
            CTextPaneSet_GetPane(self->panes, i)->pos.x = self->scale.x * (CTextPaneSet_GetPane(self->panes, i)->pos.x - centerX) + centerX;
        }
    }
    if (model != NULL) {
        Model_dtor(model, 1);
    }
}
}
#pragma cplusplus reset
