/* game/race2/menu_strap_menu_task__80096BC8.c: StrapMenu_Init. Belongs to game/race2/menu_strap_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80096BC8 size 0x110 proven: creates StrapDisp */
#include "wb/race2.h"

typedef struct StrapMenu {
    StrapFiles *files; /* 0x0 */
    void **disp[2]; /* 0x4 */
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30;
    u8 unk31[3];
    s32 unk34;
    u8 unk38;
} StrapMenu;
void Model_SetAlpha(void *model, u8 alpha);
u64 OSGetTime(void);
void *SceneManager_GetLayer(void *self, s32 layer);
void StrapDisp_Load(void **self, StrapFiles *files, s32 index);
void StrapDisp_Start(void **self);
void **StrapDisp_ctor(void **self);
void **operator_new(u32 size, s32 heap);
extern void *g_sceneManager;
extern s32 lbl_803B1F58;
extern s32 lbl_803B1F5C;
extern u64 sStrapStartTime;

/* Sets up the wrist strap screen: creates its two pictures, both invisible at first, and notes the start time. */
void StrapMenu_Init(StrapMenu *self, StrapFiles *files) {
    void **disp;

    self->files = files;
    disp = operator_new(4, 0);
    if (disp != NULL) {
        disp = StrapDisp_ctor(disp);
    }
    self->disp[0] = disp;
    StrapDisp_Load(self->disp[0], self->files, 0);
    StrapDisp_Start(self->disp[0]);
    disp = operator_new(4, 0);
    if (disp != NULL) {
        disp = StrapDisp_ctor(disp);
    }
    self->disp[1] = disp;
    StrapDisp_Load(self->disp[1], self->files, 1);
    StrapDisp_Start(self->disp[1]);
    /* Start values of the steps and timers of the screen. */
    self->unk14 = 2;
    self->unk18 = 0;
    self->unk34 = 0;
    self->unk20 = 0;
    lbl_803B1F5C = 0;
    lbl_803B1F58 = 0;
    sStrapStartTime = OSGetTime();
    self->unk1C = 0;
    self->unk2C = 0;
    self->unk38 = 0;
    SceneManager_GetLayer(g_sceneManager, 0xA);
    self->unkC = 0;
    self->unk10 = 0;
    self->unk24 = 1;
    self->unk28 = 0;
    self->unk30 = 0;
    /* Fully transparent; they are faded in later. */
    Model_SetAlpha(*self->disp[0], 0);
    Model_SetAlpha(*self->disp[1], 0);
}
