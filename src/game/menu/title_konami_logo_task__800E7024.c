/* game/menu/title_konami_logo_task__800E7024.c: CKonamiLogoTask_WaitLoad. Belongs to game/menu/title_konami_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E7024 size 0x7C proven: vtable slot +34 of RTTI class CKonamiLogoTask */
#include "wb/menu.h"

extern void *g_sceneManager;
extern void *gSoundManager;
void CKonamiLogoFile_Update(void *self);
s32 CKonamiLogoFile_IsLoaded(void *self);
void CKonamiLogo_Start(void *self, void *file);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void SoundManager_LoadGroup(void *self, s32 group);

#pragma cplusplus on
extern "C" {
class CKonamiLogoTask {
public:
    u8 task[0x10];
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void NextState(); /* 0x1C */
    u8 unk14[8];
    void *logo;     /* 0x1C */
    void *logoFile; /* 0x20 */
};

/* Loading step of the KONAMI logo task: when the logo file is ready, it starts the logo, switches outlines off,
 * begins to load sound group 0 and goes to the running step. */
s32 CKonamiLogoTask_WaitLoad(CKonamiLogoTask *self) {
    CKonamiLogoFile_Update(self->logoFile);
    if (CKonamiLogoFile_IsLoaded(self->logoFile)) {
        CKonamiLogo_Start(self->logo, self->logoFile);
        SceneManager_SetOutlineEnabled(g_sceneManager, 0);
        SoundManager_LoadGroup(gSoundManager, 0);
        self->NextState();
    }
    return 0;
}
}
#pragma cplusplus reset
