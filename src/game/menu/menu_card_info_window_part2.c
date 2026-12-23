/* game/menu/menu_card_info_window_part2.c  0x800CF358-0x800CF444. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardInfoWindow_CreateInstance(void);
void CCardInfoWindow_DeleteInstance(void);
s32 CCardInfoWindow_WaitLoad(void *arg0);
void *CCardInfoWindow_ctor(void *arg0);
void *CCardInfoWindow_dtor(void *self, s32 flag);
void MenuData_Create(void);
void MenuData_Load(s32 *arg0);
s32 TextData_Create(void);
extern void *gCardInfoWindow;
extern s32 *gMenuData;
extern void *g_graphics;
s32 operator_new(s32 arg0, s32 arg1);

/* 800CF358 size 0xB0 proven: creates singleton lbl_803B1FD0 */
void CCardInfoWindow_CreateInstance(void) {
    s32 temp_r3;
    s32 var_r31;

    if ((void *) gCardInfoWindow == NULL) {
        temp_r3 = operator_new(0x2D4, 1);
        var_r31 = temp_r3;
        if (temp_r3 != 0) {
            var_r31 = CCardInfoWindow_ctor((void *) temp_r3);
        }
        gCardInfoWindow = (void *) var_r31;
        if ((s32) M2C_FIELD(var_r31, u8 *, 0x244) == 0) {
            if ((s32) M2C_FIELD(g_graphics, u8 *, 0x18) != 0) {
                M2C_FIELD(var_r31, f32 *, 0x2B4) = 0.75f;
                M2C_FIELD(var_r31, f32 *, 0x2BC) = 1.0f;
                M2C_FIELD(var_r31, f32 *, 0x2B8) = 1.0f;
            } else {
                M2C_FIELD(var_r31, f32 *, 0x2BC) = 1.0f;
                M2C_FIELD(var_r31, f32 *, 0x2B8) = 1.0f;
                M2C_FIELD(var_r31, f32 *, 0x2B4) = 1.0f;
            }
            TextData_Create();
            MenuData_Create();
            MenuData_Load(gMenuData);
            CCardInfoWindow_WaitLoad((void *) var_r31);
        }
    }
}

/* 800CF408 size 0x3C proven: deletes singleton */
/* Deletes the single Card Details page object (gCardInfoWindow), if there is one. */
void CCardInfoWindow_DeleteInstance(void) {
    if (gCardInfoWindow != NULL) {
        if (gCardInfoWindow != NULL) {
            CCardInfoWindow_dtor(gCardInfoWindow, 1);
            gCardInfoWindow = NULL;
        }
    }
}
