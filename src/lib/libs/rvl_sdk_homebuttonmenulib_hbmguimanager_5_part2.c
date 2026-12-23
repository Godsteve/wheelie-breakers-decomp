/* lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_5_part2.c  0x801C4FE4-0x801C51CC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 GetParent__Q36nw4hbm3lyt4PaneCFv(void *arg0);
s32 IsVisible__Q36nw4hbm3lyt4PaneCFv(void *arg0);
s32 isVisible__Q310homebutton3gui13PaneComponentFv(void *arg0);
s32 is_visible__Q210homebutton3guiFPQ36nw4hbm3lyt4Pane(void *arg0);

/* 801C4FE4 size 0x100 likely: walks parents testing visible flag */
s32 is_visible__Q210homebutton3guiFPQ36nw4hbm3lyt4Pane(void *arg0) {
    void *temp_r31;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    if (!(M2C_FIELD(arg0, u8 *, 0xCF) & 1)) {
        return 0;
    }
    temp_r3 = M2C_FIELD(arg0, void **, 0xC);
    if (temp_r3 == NULL) {
        return 1;
    }
    if (!(M2C_FIELD(temp_r3, u8 *, 0xCF) & 1)) {
        return 0;
    }
    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0xC);
    if (temp_r3_2 == NULL) {
        return 1;
    }
    if (!(M2C_FIELD(temp_r3_2, u8 *, 0xCF) & 1)) {
        return 0;
    }
    temp_r3_3 = M2C_FIELD(temp_r3_2, void **, 0xC);
    if (temp_r3_3 == NULL) {
        return 1;
    }
    if (!(M2C_FIELD(temp_r3_3, u8 *, 0xCF) & 1)) {
        return 0;
    }
    temp_r31 = M2C_FIELD(temp_r3_3, void **, 0xC);
    if (temp_r31 == NULL) {
        return 1;
    }
    if (IsVisible__Q36nw4hbm3lyt4PaneCFv(temp_r31) == 0) {
        return 0;
    }
    if (GetParent__Q36nw4hbm3lyt4PaneCFv(temp_r31) == 0) {
        return 1;
    }
    return is_visible__Q210homebutton3guiFPQ36nw4hbm3lyt4Pane(GetParent__Q36nw4hbm3lyt4PaneCFv(temp_r31));
}

/* 801C50E4 size 0xC likely: position in the library object order, behaviour and call structure */
s32 IsVisible__Q36nw4hbm3lyt4PaneCFv(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xCF) & 1;
}

/* 801C50F0 size 0x8 likely: position in the library object order, behaviour and call structure */
s32 GetParent__Q36nw4hbm3lyt4PaneCFv(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC);
}

/* 801C50F8 size 0xD4 likely: position in the library object order, behaviour and call structure */
s32 isVisible__Q310homebutton3gui13PaneComponentFv(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;

    temp_r3_2 = M2C_FIELD(arg0, void **, 0x2C);
    if (!(M2C_FIELD(temp_r3_2, u8 *, 0xCF) & 1)) {
        return 0;
    }
    temp_r3_3 = M2C_FIELD(temp_r3_2, void **, 0xC);
    if (temp_r3_3 == NULL) {
        return 1;
    }
    if (!(M2C_FIELD(temp_r3_3, u8 *, 0xCF) & 1)) {
        return 0;
    }
    temp_r3_4 = M2C_FIELD(temp_r3_3, void **, 0xC);
    if (temp_r3_4 == NULL) {
        return 1;
    }
    if (!(M2C_FIELD(temp_r3_4, u8 *, 0xCF) & 1)) {
        return 0;
    }
    temp_r3_5 = M2C_FIELD(temp_r3_4, void **, 0xC);
    if (temp_r3_5 == NULL) {
        return 1;
    }
    if (!(M2C_FIELD(temp_r3_5, u8 *, 0xCF) & 1)) {
        return 0;
    }
    temp_r3_6 = M2C_FIELD(temp_r3_5, void **, 0xC);
    if (temp_r3_6 == NULL) {
        return 1;
    }
    if (!(M2C_FIELD(temp_r3_6, u8 *, 0xCF) & 1)) {
        return 0;
    }
    temp_r3 = M2C_FIELD(temp_r3_6, void **, 0xC);
    if (temp_r3 == NULL) {
        return 1;
    }
    return is_visible__Q210homebutton3guiFPQ36nw4hbm3lyt4Pane(temp_r3);
}
