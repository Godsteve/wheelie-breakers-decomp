/* game/menu/race_race_hud_replay__80118644.c: RaceReplayHud_Create. Belongs to game/menu/race_race_hud_replay.c, kept apart because its declarations differ from its neighbours'. */
/* 80118644 size 0x2D0 proven: text 20.2.1766 "Replay" */
#include "wb/menu.h"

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

typedef struct RaceReplayHud {
    s32 isActive;
    s32 state;                  /* 0 hidden, 1 shown, 2 finished */
    const char *text;           /* 0x08 "REPLAY" */
    TextPaneSet *panes;
    Vec3f scale;                /* 0x10 */
} RaceReplayHud;

static inline void RaceReplayHud_SetScale(RaceReplayHud *self, Vec3f scale) {
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
}

/* Makes the text that is shown during a replay. The text (number 1766) is placed by a node of a layout model,
 * which is only needed for a moment. In race mode 2 (tutorial) nothing is made and the text stays off. */
void RaceReplayHud_Create(RaceReplayHud *self, HudRace *race) {
    RaceReplayHud_SetScale(self, gRaceHudScale);
    if (race->mode != 2) {
        void *textData = gTextData;
        char nodeName[16] = "Model1";
        HudText textId = {20, 2, 1766};
        TextPaneSet *panes = (TextPaneSet *)operator_new(0x14, 1);
        if (panes != NULL) {
            panes = CTextPaneSet_ctor(panes);
        }
        self->panes = panes;

        s32 x;
        s32 y;
        s32 width;
        s32 height;
        /* the text is scaled around the middle of the screen area */
        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);
        void *layout;
        void *file;
        s32 centerX = (x + width) / 2;

        /* the layout model only gives the place of the text */
        file = RaceResource_GetRaceGuiFile(race, 0x5E);
        layout = operator_new(0x34, 1);
        if (layout != NULL) {
            layout = Model_ctorFile(layout, file, 0);
        }
        void *node = NULL;
        if (Model_FindNode(layout, nodeName, &node)) {
            CTextPaneSet_CreateFromNode(self->panes, &node);
            /* move the panes for widescreen */
            self->panes->first.pos.x = (f32)centerX + self->scale.x * (self->panes->first.pos.x - (f32)centerX);
            for (u32 i = 0; i < self->panes->count; i++) {
                CTextPaneSet_GetPane(self->panes, i)->pos.x =
                    (f32)centerX + self->scale.x * (CTextPaneSet_GetPane(self->panes, i)->pos.x - (f32)centerX);
            }
        }
        /* the layout model has done its work */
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
