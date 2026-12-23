/* game/menu/matchup_match_up_top_task__8011C970.c: CMatchUpTopView_SetItemState. Belongs to game/menu/matchup_match_up_top_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011C970 size 0x194 proven: 0 select, 1 idle, 2 decide anims */
#include "wb/menu.h"

typedef struct Anm {
    u8 unk0[0x20];
    s32 length;
} Anm;

typedef struct CMatchUpTopView {
    void *models[14];
    Anm *anims[31];             /* 0x38: six per item */
    Vec3f modelPos[7];          /* 0xB4 */
    u8 unk108[8];
    s32 itemState[5];           /* 0x110 */
    s32 cursor;
    s32 visible;
    Vec3f textPos[12];          /* 0x12C */
    Vec3f textSize[12];         /* 0x1BC */
    s32 fontSize[12];           /* 0x24C */
    s32 textAlign[12];          /* 0x27C: 0 left, 2 centre */
    const char *texts[12];      /* 0x2AC: helps start at 6 */
    CButtonGuide *guide;
    f32 widthScale;             /* 0.75 in widescreen */
} CMatchUpTopView;
void Anm_Restart(Anm *anm);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *obj);

/* attaches the two animations that belong to the state and starts them */
void CMatchUpTopView_SetItemState(CMatchUpTopView *self, s32 item, s32 state) {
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
