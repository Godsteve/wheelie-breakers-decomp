/* game/menu/story_prologue_task.c  0x800D4298-0x800D43FC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CPrologueFile_ctor(void *arg0);
void *CPrologueFile_dtor(void *arg0, s32 arg1);
void *CPrologue_ctor(void *arg0);
void *CPrologue_dtor(void *arg0, s32 arg1);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void LayoutText_CreateInstance(void);
void MenuData_StopBgm(void *arg0);
void *Model_dtor(void *arg0, s32 arg1);
s32 TextData_Create(void);
void __dl__FPv(s32 arg0);
extern void *gMenuData;
void operator_delete_array(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800D4298 size 0x8C tested: 0x48 object of CPrologueTask, starts file and stops BGM | live: off: fields keep 4C */
void *CPrologue_ctor(void *arg0) {
    s32 var_r3;

    TextData_Create();
    M2C_FIELD(arg0, s32 *, 0) = 0;
    var_r3 = operator_new(8, 1);
    if (var_r3 != 0) {
        var_r3 = CPrologueFile_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0) = var_r3;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    LayoutText_CreateInstance();
    if ((void *) gMenuData != NULL) {
        MenuData_StopBgm(gMenuData);
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 0x3C;
    M2C_FIELD(arg0, s8 *, 0x38) = 2;
    return arg0;
}

/* 800D4324 size 0xD8 tested: frees file, model, panes | live: off: object not taken apart */
void *CPrologue_dtor(void *arg0, s32 arg1) {
    CTextPaneSet *temp_r3_3;
    s32 *temp_r3_4;
    s32 temp_r3_5;
    void *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 0);
        if (temp_r3 != NULL) {
            CPrologueFile_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 0) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, void **, 0x10);
        if (temp_r3_2 != NULL) {
            Model_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, void **, 0x10) = NULL;
        }
        temp_r3_3 = M2C_FIELD(arg0, CTextPaneSet **, 0x30);
        if (temp_r3_3 != NULL) {
            CTextPaneSet_dtor(temp_r3_3, 1);
            M2C_FIELD(arg0, CTextPaneSet **, 0x30) = NULL;
        }
        temp_r3_4 = M2C_FIELD(arg0, s32 **, 0x14);
        if (temp_r3_4 != NULL) {
            G3dResource_dtor(temp_r3_4, 1);
            M2C_FIELD(arg0, s32 **, 0x14) = NULL;
        }
        temp_r3_5 = M2C_FIELD(arg0, s32 *, 4);
        if (temp_r3_5 != 0) {
            operator_delete_array(temp_r3_5);
            M2C_FIELD(arg0, s32 *, 4) = 0;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
