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
