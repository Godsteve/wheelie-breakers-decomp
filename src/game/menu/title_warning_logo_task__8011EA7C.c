/* game/menu/title_warning_logo_task__8011EA7C.c: CWarningLogo_Start. Belongs to game/menu/title_warning_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011EA7C size 0xC4 proven: creates view, start time */
#include "wb/menu.h"

typedef long long OSTime;
OSTime OSGetTime(void);
void *operator_new(u32 size, s32 heap);
void CWarningLogoView_Create(void *view, void *file, s32 heap);
void CWarningLogoView_Reset(void *view);
void *CWarningLogoView_ctor(void *view);
void Model_SetAlpha(void *model, u8 alpha);
extern void *g_sceneManager;
extern OSTime sWarningLogoTimePrev;
extern OSTime sWarningLogoTimeSum;

typedef struct CWarningLogo {
    void *file;
    void **view;        /* the view holds only its model */
    s32 isRunning;
    s32 unkC;
    s32 step;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 isSkipped;
} CWarningLogo;

/* Starts the screen that says that an extension controller is required: builds the picture from the loaded file,
 * sets the clock to zero, and makes the picture fully transparent so that it can be faded in. */
void CWarningLogo_Start(CWarningLogo *self, void *file) {
    void *view;

    self->file = file;
    view = operator_new(4, 0);
    if (view != NULL) {
        view = CWarningLogoView_ctor(view);
    }
    self->view = view;
    CWarningLogoView_Create(view, self->file, 0);
    CWarningLogoView_Reset(self->view);
    self->unkC = 2;
    self->step = 0;
    self->unk18 = 0;
    /* time inside the present second, and the clock at the last frame */
    sWarningLogoTimeSum = 0;
    sWarningLogoTimePrev = OSGetTime();
    self->unk14 = 0;
    self->unk24 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->unk20 = 0;
    self->isRunning = 1;
    self->unk1C = 1;
    self->isSkipped = 0;
    Model_SetAlpha(self->view[0], 0);
}
