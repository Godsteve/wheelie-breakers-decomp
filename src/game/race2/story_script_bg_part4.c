/* game/race2/story_script_bg_part4.c  0x8009E7A0-0x8009E868. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void Anm_Restart(Anm *self);
void *Anm_dtor(Anm *self, s32 arg1);
void CScriptBgSolid_OnRelease(CScriptBgSolid *self);
void CScriptBgSolid_RestartAnm(CScriptBgSolid *self);
void CScriptObjBase_Release(void *arg0);

/* 8009E7A0 size 0x7C proven: CScriptBgSolid vtable+0C */
/* Deletes the two animations and then the common part of the object. */
void CScriptBgSolid_OnRelease(CScriptBgSolid *self) {
    Anm *oldAnm;
    CScriptBgSolid *anmSlot;
    s32 anmNo;

    anmNo = 0;
    anmSlot = self;
    do {
        oldAnm = anmSlot->anmV[0];
        if (oldAnm != NULL) {
            Anm_dtor(oldAnm, 1);
            anmSlot->anmV[0] = NULL;
        }
        anmNo += 1;
        anmSlot = (CScriptBgSolid *)((s8 *)anmSlot + 4);
    } while (anmNo < 2);
    CScriptObjBase_Release(self);
}

/* 8009E81C size 0x4C proven: restarts both anims; used by background change op */
/* Starts both animations of the hologram background again. */
void CScriptBgSolid_RestartAnm(CScriptBgSolid *self) {
    CScriptBgSolid *anmSlot;
    s32 anmNo;

    anmSlot = self;
    anmNo = 0;
    do {
        Anm_Restart(anmSlot->anmV[0]);
        anmNo += 1;
        anmSlot = (CScriptBgSolid *)((s8 *)anmSlot + 4);
    } while (anmNo < 2);
}
