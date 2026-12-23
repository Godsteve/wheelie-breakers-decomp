/* game/menu/tune_dekki_edit_main_part4.c  0x800D9A28-0x800D9A4C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardListPanel_ClearSlots(CCardListPanel *self);
M2C_UNK CCardListPanel_SetScrollRate(s32);
M2C_UNK CCardListPanel_SetTabCount(s32);
void CDekkiEditView_ClearSlots(s32 *arg0);
void CDekkiEditView_SetDestinyCard(void **arg0, s16 arg1);
void CDekkiEditView_SetScrollRate(s32 *arg0);
void CDekkiEditView_SetTabCount(s32 *arg0);

/* 800D9A28 size 0x8 proven: forwards */
void CDekkiEditView_ClearSlots(s32 *arg0) {
    CCardListPanel_ClearSlots((CCardListPanel *) *arg0);
}

/* 800D9A30 size 0x8 proven: forwards */
void CDekkiEditView_SetTabCount(s32 *arg0) {
    CCardListPanel_SetTabCount(*arg0);
}

/* 800D9A38 size 0x8 proven: forwards */
void CDekkiEditView_SetScrollRate(s32 *arg0) {
    CCardListPanel_SetScrollRate(*arg0);
}

/* 800D9A40 size 0xC tested: live test: Code: the caller passes save slot +39A, the destiny card. The list panel compares +DD2 (destinyCard) with the slot's card to draw the mark. | was CDekkiEditView_SetFavoriteCard */
void CDekkiEditView_SetDestinyCard(void **arg0, s16 arg1) {
    M2C_FIELD(*arg0, s16 *, 0xDD2) = arg1;
}
