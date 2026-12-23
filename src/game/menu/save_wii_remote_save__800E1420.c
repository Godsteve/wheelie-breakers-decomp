/* game/menu/save_wii_remote_save__800E1420.c: CWiiRemoteSaveView_ShowProgress. Belongs to game/menu/save_wii_remote_save.c, kept apart because its declarations differ from its neighbours'. */
/* 800E1420 size 0x70 tested: copies position, shows part 4 and restarts anim | live: shows the ring of green dots (writing) at the given place 200,200 */
#include "wb/menu.h"

typedef struct RemoteSaveView {
    /* 0x00 */ u8 unk0[0x48];
    /* 0x48 */ void *progressModel;
    /* 0x4C */ u8 unk4C[4];
    /* 0x50 */ void **progressAnims;
    /* 0x54 */ u8 unk54[0x5A];
    /* 0xAE */ u8 progressVisible;
    /* 0xAF */ u8 unkAF;
    /* 0xB0 */ Vec3f progressPos;
} RemoteSaveView;

void *memcpy(void *dst, const void *src, u32 size);
void *Anm_GetObj(void *anim);
void Model_SetAnim(void *model, void *animObj);

/* Sets the place of the progress picture and shows or hides it. When it is shown, its animation starts again. */
void CWiiRemoteSaveView_ShowProgress(RemoteSaveView *self, Vec3f *pos, u8 visible) {
    memcpy(&self->progressPos, pos, sizeof(Vec3f));
    self->progressVisible = visible;
    if (visible == 1) {
        Anm_Restart(self->progressAnims[0]);
        Model_SetAnim(self->progressModel, Anm_GetObj(self->progressAnims[0]));
    }
}
