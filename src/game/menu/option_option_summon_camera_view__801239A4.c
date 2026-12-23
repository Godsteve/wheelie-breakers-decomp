/* game/menu/option_option_summon_camera_view__801239A4.c: OptionSummonCameraView_SetItemState. Belongs to game/menu/option_option_summon_camera_view.c, kept apart because its declarations differ from its neighbours'. */
/* 801239A4 size 0x194 proven: 0, 1, 2 anims */
#include "wb/menu.h"

typedef struct Anm {
    u8 unk0[0x20];
    s32 length;
} Anm;

typedef struct OptionSummonCameraView {
    void *models[10];
    Vec3f modelPos[5];          /* 0x28 */
    Anm *anims[15];             /* 0x64 */
    s32 itemState[2];           /* 0xA0 */
    s32 cursor;                 /* 0 on, 1 off */
    s32 visible;
    Vec3f textPos[5];           /* 0xB0 */
    Vec3f textSize[5];          /* 0xEC */
    s32 fontSize[5];            /* 0x128 */
    s32 textAlign[5];           /* 0x13C: 0 left, 2 centre */
    const char *texts[5];       /* 0x150: helps start at 3 */
    u8 canClose;                /* 0x164: show the button help */
    f32 widthScale;             /* 0.75 in widescreen */
} OptionSummonCameraView;
void Anm_Restart(Anm *anm);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *obj);

/* attaches the two animations that belong to the state and starts them */
void OptionSummonCameraView_SetItemState(OptionSummonCameraView *self, s32 item, s32 state) {
    Anm **anm;

    switch (state) {
    case 0:
        self->itemState[item] = 0;
        anm = &self->anims[item * 6];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[item], Anm_GetObj(*anm));
        anm = &self->anims[item * 6 + 1];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[item], Anm_GetObj(*anm));
        break;
    case 1:
        anm = &self->anims[item * 6 + 2];
        self->itemState[item] = 1;
        Anm_Restart(*anm);
        Model_SetAnim(self->models[item], Anm_GetObj(*anm));
        anm = &self->anims[item * 6 + 3];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[item], Anm_GetObj(*anm));
        break;
    case 2:
        anm = &self->anims[item * 6 + 4];
        self->itemState[item] = 2;
        Anm_Restart(*anm);
        Model_SetAnim(self->models[item], Anm_GetObj(*anm));
        anm = &self->anims[item * 6 + 5];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[item], Anm_GetObj(*anm));
        break;
    }
}
