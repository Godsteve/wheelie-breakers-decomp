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
