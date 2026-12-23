/* game/story/menu_profiledatactrl__800A8FB8.c: ProfileDataCtrl_Setup. Belongs to game/story/menu_profiledatactrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800A8FB8 size 0x13C tested: creates and loads the view; class name invented | live: off: black screen */
#include "wb/story.h"

extern void *gTextData;
extern void *g_sceneManager;

/* 4 entries each, 2 used: with a loaded slot, and with an empty one */
static s32 sLoadTitleFile[4] = { 12, 12 };
static s32 sLoadTitleIndex[4] = { 0x689, 0x4C0 };
static s32 sSaveTitleFile[4] = { 12, 12 };
static s32 sSaveTitleIndex[4] = { 0x689, 0x4C0 };
extern const s32 lbl_802A69C0[]; /* load titles: group, all 0 */
extern const s32 lbl_802A69D0[]; /* titles of the other mode: group, all 0 */

typedef struct ProfileDataCtrl {
    void *menuBase; /* 0x000 */
    void *view; /* 0x004 */
    u8 unk8[0x4];
    s32 state; /* 0x00C */
    s32 cursor; /* 0x010 */
    u8 unk14; /* 0x014 */
    u8 unk15[0x3];
    s32 result; /* 0x018: 0 loaded, 1 empty slot, 2 cancelled, 3 deleted */
    u8 isLoad; /* 0x01C */
    u8 unk1D[0x3];
    void *titles[2]; /* 0x020 */
    u8 unk28[0x4];
    u8 deciding; /* 0x02C */
    u8 unk2D[0x3];
    s32 decision; /* 0x030: what ProfileDataView_Decide returned */
} ProfileDataCtrl;

#pragma cplusplus on
extern "C" {
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, void *text);
void *SceneManager_GetLayer(void *self, s32 layer);
void *ProfileDataView_ctor(void *self, u8 isLoad);
void ProfileDataView_Load(void *self, void *menuBase);
void ProfileDataView_Start(void *self);

/* Prepares the profile list once the files are loaded: fetches the titles for its mode (+1C), then creates and
 * starts the view. menuBase is the shared menu frame with title and help line. */
void ProfileDataCtrl_Setup(ProfileDataCtrl *self, void *menuBase) {
    /* Nothing decided yet. */
    self->deciding = 0;
    self->decision = 0;
    self->result = 0;
    self->menuBase = menuBase;
    void *textData = gTextData;
    if (textData != NULL) {
        for (s32 i = 0; i < 2; i++) {
            /* Each mode has its own title table; both hold the same text numbers. */
            if (self->isLoad) {
                self->titles[i] = TextData_GetText(textData, sLoadTitleFile[i], lbl_802A69C0[i], sLoadTitleIndex[i]);
            } else {
                self->titles[i] = TextData_GetText(textData, sSaveTitleFile[i], lbl_802A69D0[i], sSaveTitleIndex[i]);
            }
        }
    }
    MenuData_SetTitle(self->menuBase, self->titles[0]);
    /* The view shows the slot list. */
    void *view = operator_new(0x374, 0);
    if (view != NULL) {
        view = ProfileDataView_ctor(view, self->isLoad);
    }
    self->view = view;
    ProfileDataView_Load(self->view, self->menuBase);
    ProfileDataView_Start(self->view);
    self->cursor = 0;
    self->unk14 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    /* From now on the controller takes input. */
    self->state = 1;
}
}
#pragma cplusplus reset
