/* game/menu/tune_dwhell_edit_task_part6.c  0x8011773C-0x80117870. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 8011773C size 0x134 tested: live test: By code: runs every frame and sets each of the four rows to the end picture of its normal or selected animation, depending on whether the item is the selected one. It plays nothing and does */
typedef struct Anm {
    u8 unk0[0x20];
    s32 length;
} Anm;

typedef struct CDWhellEditView {
    void *models[16];
    Anm *anims[36];           /* 0x40: per row 0 normal, 1 chosen */
    s32 rowState[4];
    u8 unkE0[0xE18];
    s32 top;                /* first shown item */
    s32 itemCount;
    s32 selected;
} CDWhellEditView;

void Anm_Restart(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *obj);

/* Gives every visible row the right animation: the row of the chosen runner looks chosen, the others normal.
 * Each row has two animations, first normal and then chosen, and both are set to their last frame. */
void CDWhellEditView_UpdateSelectedRow(CDWhellEditView *self) {
    s32 row;

    for (row = 0; row < 4; row++) {
        s32 item = self->top + row;
        if (item >= self->itemCount) {
            /* the list goes round, so start again at the first entry */
            item %= self->itemCount;
        }
        if (item == self->selected) {
            const s32 anim = row * 2 + 1;
            self->rowState[row] = 1;
            Anm_Restart(self->anims[anim]);
            Model_SetAnim(self->models[row], Anm_GetObj(self->anims[anim]));
            Anm_SetFrame(self->anims[anim], (f32)self->anims[anim]->length);
        } else {
            const s32 anim = row * 2;
            self->rowState[row] = 0;
            Anm_Restart(self->anims[anim]);
            Model_SetAnim(self->models[row], Anm_GetObj(self->anims[anim]));
            Anm_SetFrame(self->anims[anim], (f32)self->anims[anim]->length);
        }
    }
}
