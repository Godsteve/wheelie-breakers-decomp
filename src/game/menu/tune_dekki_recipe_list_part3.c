/* game/menu/tune_dekki_recipe_list_part3.c  0x800D63A4-0x800D64F4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDekkiRecipeList_Down(CDekkiRecipeList *self);
void CDekkiRecipeList_Up(CDekkiRecipeList *self);
void CScrollList_Down(CScrollList *self);
void CScrollList_Up(CScrollList *self);
void SoundManager_Play(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0, f32 farg1);
extern s32 *gSoundManager;
extern f32 lbl_803B4548;

/* 800D63A4 size 0xA8 proven: mode 0: list up; mode 1: row -5 */
void CDekkiRecipeList_Up(CDekkiRecipeList *self) {
    u8 temp_r0;
    u8 temp_r4;

    temp_r0 = self->focus;
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        if ((s32) self->count != 0) {
            CScrollList_Up((CScrollList *) self->list);
            self->unk8C_[0x288] = 1;
        }
        break;
    case 1:
        temp_r4 = self->cardCursorX;
        self->unk8C_[0x288] = 1;
        self->cardCursorY = temp_r4;
        self->cardCursorX = temp_r4 - 5;
        break;
    }
    if ((u8) self->unk8C_[0x288] == 1) {
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, 1.0f, lbl_803B4548);
    }
}

/* 800D644C size 0xA8 proven: mode 0: list down; mode 1: row +5 */
void CDekkiRecipeList_Down(CDekkiRecipeList *self) {
    u8 temp_r0;
    u8 temp_r4;

    temp_r0 = self->focus;
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        if ((s32) self->count != 0) {
            CScrollList_Down((CScrollList *) self->list);
            self->unk8C_[0x288] = 1;
        }
        break;
    case 1:
        temp_r4 = self->cardCursorX;
        self->unk8C_[0x288] = 1;
        self->cardCursorY = temp_r4;
        self->cardCursorX = temp_r4 + 5;
        break;
    }
    if ((u8) self->unk8C_[0x288] == 1) {
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, 1.0f, lbl_803B4548);
    }
}
