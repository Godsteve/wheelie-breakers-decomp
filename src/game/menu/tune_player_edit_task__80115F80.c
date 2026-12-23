/* game/menu/tune_player_edit_task__80115F80.c: CPlayerEditView_UpdateSelectedRow. Belongs to game/menu/tune_player_edit_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80115F80 size 0x134 tested: live test: Code: it is called on every ExecInput and sets each row's animation to its last frame according to 'selected', which comes from the saved costume. The cursor is not involved. | was CPlayerE */
#include "wb/menu.h"

typedef struct Anm {
    u8 unk0[0x20];
    s32 length;
} Anm;

typedef struct CPlayerEditView {
    void *models[16];
    Anm *anims[37];           /* 0x40: per row 0 normal, 1 chosen */
    s32 rowState[4];
    u8 unkE4[0xE18];
    s32 top;                /* first shown item */
    s32 itemCount;
    s32 selected;
} CPlayerEditView;

void Anm_Restart(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *obj);

/* Sets the picture of each of the four rows: the entry that is chosen in the save file looks different from the
 * others. Called every frame. */
void CPlayerEditView_UpdateSelectedRow(CPlayerEditView *self) {
    s32 row;

    for (row = 0; row < 4; row++) {
        s32 item = self->top + row;
        /* the list runs around */
        if (item >= self->itemCount) {
            item %= self->itemCount;
        }
        /* two animations per row: even = normal, odd = chosen; both jump to their last frame */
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
