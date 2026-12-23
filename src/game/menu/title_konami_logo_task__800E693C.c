/* game/menu/title_konami_logo_task__800E693C.c: CKonamiLogo_Start. Belongs to game/menu/title_konami_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E693C size 0xC8 proven: creates view, start time */
#include "wb/menu.h"

extern void *g_sceneManager;
extern u64 sKonamiLogoTimePrev;
extern s64 sKonamiLogoTimeSum;
void *operator_new(u32 size, s32 heap);
void *CKonamiLogoView_ctor(void *self);
void CKonamiLogoView_Create(void **self, void *menuCommon, s32 option);
void CKonamiLogoView_Reset(void **self);
u64 OSGetTime(void);
void Model_SetAlpha(void *self, u8 alpha);

typedef struct KonamiLogo {
    /* 0x0 */ void *menuCommon;
    /* 0x4 */ void **view;  /* first field: model */
    /* 0x8 */ s32 unk8;
    /* 0xC */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s8 unk28;
    /* 0x29 */ u8 unk29_[0x3];
    /* 0x2C */ s32 unk2C;
} KonamiLogo;

/* Starts the KONAMI logo: creates the view, makes the logo invisible, clears the timer and begins with the fade
 * in. */
void CKonamiLogo_Start(KonamiLogo *self, void *menuCommon) {
    void **view;

    self->menuCommon = menuCommon;
    view = operator_new(4, 0);
    if (view != NULL) {
        view = CKonamiLogoView_ctor(view);
    }
    self->view = view;
    CKonamiLogoView_Create(self->view, self->menuCommon, 0);
    CKonamiLogoView_Reset(self->view);
    self->unkC = 2;
    self->unk10 = 0;
    self->unk18 = 0;
    /* the screen measures real time, not frames */
    sKonamiLogoTimeSum = 0;
    sKonamiLogoTimePrev = OSGetTime();
    self->unk14 = 0;
    self->unk24 = 0;
    self->unk2C = 0;
    SceneManager_GetLayer(g_sceneManager, 0xA);
    self->unk20 = 0;
    self->unk8 = 1;
    /* fade in is running, fade out (unk20) is not */
    self->unk1C = 1;
    self->unk28 = 0;
    /* invisible at first */
    Model_SetAlpha(*self->view, 0);
}
