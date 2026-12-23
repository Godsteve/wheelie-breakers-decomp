/* game/race2/menu_title_task__80089FA4.c: Title_Init. Belongs to game/race2/menu_title_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80089FA4 size 0x80 proven: creates TitleDisp */
#include "wb/race2.h"

s32 operator_new(s32 arg0, s32 arg1);
extern GameData *gGameData;
extern void *g_sceneManager;
void *TitleDisp_ctor(void *self);
void TitleDisp_Load(void *self, TitleFiles *files);
void TitleDisp_Start(void *self);
void *SceneManager_GetLayer(void *self, s32 layer);
typedef struct Title {
    TitleFiles *files; /* 0x0 */
    void *disp; /* 0x4 */
    s32 state; /* 0x8 */
    u8 unkC[0xC];
    s32 unk18; /* 0x18 */
    u8 unk1C[8];
    s32 unk24; /* 0x24 */
} Title;

/* Creates the title picture when all files are loaded and starts to wait for the A button (state 1). */
void Title_Init(Title *self, TitleFiles *files) {
    void *disp;

    self->files = files;
    disp = (void *) operator_new(0x44, 0);
    if (disp != NULL) {
        disp = TitleDisp_ctor(disp);
    }
    self->disp = disp;
    TitleDisp_Load(self->disp, self->files);
    TitleDisp_Start(self->disp);
    self->unk18 = 0;
    self->unk24 = 0;
    SceneManager_GetLayer(g_sceneManager, 0xA);
    self->state = 1;
    gGameData->flag7B34[3] = 1;
}
