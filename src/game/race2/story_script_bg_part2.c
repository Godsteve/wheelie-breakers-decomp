/* game/race2/story_script_bg_part2.c  0x8009E55C-0x8009E5A4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *Anm_dtor(Anm *self, s32 arg1);
void CScriptBg_OnRelease(CScriptBg *self);
void CScriptObjBase_Release(void *arg0);

/* 8009E55C size 0x48 proven: CScriptBg vtable+0C */
void CScriptBg_OnRelease(CScriptBg *self) {
    Anm *temp_r3;

    CScriptObjBase_Release(self);
    temp_r3 = self->anm;
    if (temp_r3 != NULL) {
        Anm_dtor(temp_r3, 1);
        self->anm = NULL;
    }
}
