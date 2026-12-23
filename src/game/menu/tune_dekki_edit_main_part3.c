/* game/menu/tune_dekki_edit_main_part3.c  0x800D9908-0x800D99C0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK Anm_SetFrame(s32, f32);
M2C_UNK CCardListPanel_SetTab(s32);
void CDekkiEditView_SetMode(void *arg0, u8 arg1);
void CDekkiEditView_SetTab(s32 *arg0);

/* 800D9908 size 0xB0 tested: deck/stock mode anims and button set | live: off while pressing right: the list changes to the trunk but the Deck/Trunk tab colours and help stay on Deck; args 0/1 */
void CDekkiEditView_SetMode(void *arg0, u8 arg1) {
    if (arg1 < 2U) {
        Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0x1C), (f32) arg1);
        Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0x20), (f32) arg1);
        switch ((s32) arg1) {                       /* irregular */
        case 0:
            M2C_FIELD(arg0, s32 *, 0x60) = (s32) M2C_FIELD(arg0, s32 *, 0x5C);
            break;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x60) = (s32) M2C_FIELD(arg0, s32 *, 0x58);
            break;
        }
        M2C_FIELD(arg0, u8 *, 0x68) = arg1;
    }
}

/* 800D99B8 size 0x8 proven: forwards to CCardListPanel_SetTab */
void CDekkiEditView_SetTab(s32 *arg0) {
    CCardListPanel_SetTab(*arg0);
}
