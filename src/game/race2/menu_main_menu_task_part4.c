/* game/race2/menu_main_menu_task_part4.c  0x8008B730-0x8008B88C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *MainMenuDisp_dtor(void *arg0, s32 arg1);
s32 MainMenu_ctor(void *arg0);
void *MainMenu_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8008B730 size 0xD4 proven: Anm_IsEnd of a button */
typedef struct MainMenuButtonDisp {
    u8 unk0[0x28];
    Anm *buttonAnm[5 * 6]; /* 0x28 six per button */
    u8 unkA0[0x118];
    s32 buttonState[5]; /* 0x1B8 */
} MainMenuButtonDisp;

/* Returns 1 when the animation of a button's current state is over. */
s32 MainMenuDisp_IsButtonAnmEnd(MainMenuButtonDisp *self, s32 button) {
    s32 isEnd = 0;

    switch (self->buttonState[button]) {
    case 0:
        isEnd = Anm_IsEnd(self->buttonAnm[button * 6]);
        break;
    case 1:
        isEnd = Anm_IsEnd(self->buttonAnm[button * 6 + 2]);
        break;
    case 2:
        /* The first answer is thrown away; only the second animation counts. */
        Anm_IsEnd(self->buttonAnm[button * 6 + 4]);
        isEnd = Anm_IsEnd(self->buttonAnm[button * 6 + 5]);
        break;
    }
    return isEnd;
}

/* 8008B804 size 0x1C proven: clears members */
s32 MainMenu_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0x10) = 0;
    return (s32) arg0;
}

/* 8008B820 size 0x6C proven: deletes display */
void *MainMenu_dtor(void *arg0, s32 arg1) {
    void *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            MainMenuDisp_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
