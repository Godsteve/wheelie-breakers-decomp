/* game/menu/tune_dekki_select_main_cpu_part2.c  0x800F7060-0x800F70A8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardInfoWindow_DeleteInstance(void);
void *CDekkiRecipeList_dtor(CDekkiRecipeList *self, s32 arg1);
void CDekkiSelectMainCpu_Release(void *arg0);

/* 800F7060 size 0x48 proven: vtable slot +14 of RTTI class CDekkiSelectMainCpu */
void CDekkiSelectMainCpu_Release(void *arg0) {
    CDekkiRecipeList *temp_r3;

    CCardInfoWindow_DeleteInstance();
    temp_r3 = M2C_FIELD(arg0, CDekkiRecipeList **, 4);
    if (temp_r3 != NULL) {
        CDekkiRecipeList_dtor(temp_r3, 1);
        M2C_FIELD(arg0, CDekkiRecipeList **, 4) = NULL;
    }
}
