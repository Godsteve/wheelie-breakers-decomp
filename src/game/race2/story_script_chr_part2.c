/* game/race2/story_script_chr_part2.c  0x8009EB84-0x8009EC84. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *Anm_dtor(Anm *self, s32 arg1);
void CScriptChr_OnRelease(CScriptChr *self);
void CScriptObjBase_Release(void *arg0);

/* 8009EB84 size 0x100 proven: CScriptChr vtable+0C */
/* Deletes all animations of the character and then the common part of the object. */
void CScriptChr_OnRelease(CScriptChr *self) {
    Anm *oldAnm;
    Anm *oldFaceAnm;
    Anm *oldIndinAnm;
    Anm *oldIndwaitAnm;
    CScriptChr *anmSlot;
    CScriptChr *faceSlot;
    CScriptChr *indinSlot;
    s32 anmNo;
    s32 faceNo;
    s32 indinNo;

    anmNo = 0;
    /* 3 normal animations. The pointer moves on by 4 bytes each round. */
    anmSlot = self;
    do {
        oldAnm = anmSlot->anm[0];
        if (oldAnm != NULL) {
            Anm_dtor(oldAnm, 1);
            anmSlot->anm[0] = NULL;
        }
        anmNo += 1;
        anmSlot = (CScriptChr *)((s8 *)anmSlot + 4);
    } while (anmNo < 3);
    /* 18 face animations. */
    faceSlot = self;
    faceNo = 0;
    do {
        oldFaceAnm = faceSlot->faceVisAnm[0];
        if (oldFaceAnm != NULL) {
            Anm_dtor(oldFaceAnm, 1);
            faceSlot->faceVisAnm[0] = NULL;
        }
        faceNo += 1;
        faceSlot = (CScriptChr *)((s8 *)faceSlot + 4);
    } while (faceNo < 0x12);
    /* The two animations for appearing, and the one for waiting. */
    indinSlot = self;
    indinNo = 0;
    do {
        oldIndinAnm = indinSlot->indinAnm[0];
        if (oldIndinAnm != NULL) {
            Anm_dtor(oldIndinAnm, 1);
            indinSlot->indinAnm[0] = NULL;
        }
        indinNo += 1;
        indinSlot = (CScriptChr *)((s8 *)indinSlot + 4);
    } while (indinNo < 2);
    oldIndwaitAnm = self->indwaitAnm;
    if (oldIndwaitAnm != NULL) {
        Anm_dtor(oldIndwaitAnm, 1);
        self->indwaitAnm = NULL;
    }
    CScriptObjBase_Release(self);
}
