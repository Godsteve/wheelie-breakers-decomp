/* game/race2/story_script_chr_part3.c  0x8009F034-0x8009F278. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

f32 Anm_GetFrame(Anm *anm);
void *Anm_GetObj(Anm *anm);
s32 Anm_IsEnd(Anm *self);
void Anm_Restart(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Anm_SetRate(Anm *anm, f32 rate);
s32 CScriptChr_IsAppearEnd(CScriptChr *self);
s32 CScriptChr_IsVanishEnd(CScriptChr *self);
s32 CScriptChr_StartAppear(CScriptChr *self);
s32 CScriptChr_StartVanish(CScriptChr *self);
void Model_RemoveAnim(void *model, void *anmObj);
void Model_SetAnim(void *model, void *anmObj);

/* 8009F034 size 0xBC proven: plays ev_Indin pair forward */
/* Plays the special animation with which some characters appear. Returns 0 when this character has none. */
s32 CScriptChr_StartAppear(CScriptChr *self) {
    if (self->chrData->hasSpecialAnm != 0) {
        /* Take the normal and the face animation off the model first. */
        Model_RemoveAnim(self->model, Anm_GetObj(self->anm[0]));
        Model_RemoveAnim(self->model, Anm_GetObj(self->faceVisAnm[self->face]));
        Anm_Restart(self->indinAnm[0]);
        Anm_Restart(self->indinAnm[1]);
        Model_SetAnim(self->model, Anm_GetObj(self->indinAnm[0]));
        Model_SetAnim(self->model, Anm_GetObj(self->indinAnm[1]));
        self->specialPlaying = 1;
    } else {
        return 0;
    }
    return 1;
}

/* 8009F0F0 size 0x118 proven: plays ev_Indin pair at rate -1 from last frame */
/* Lets a character with a special animation vanish: the animation for appearing is played backwards. Returns 0
 * when this character has none. */
s32 CScriptChr_StartVanish(CScriptChr *self) {
    if (self->chrData->hasSpecialAnm != 0) {
        Model_RemoveAnim(self->model, Anm_GetObj(self->anm[0]));
        Model_RemoveAnim(self->model, Anm_GetObj(self->faceVisAnm[self->face]));
        /* Speed -1, starting at the last frame. */
        Anm_SetRate(self->indinAnm[0], -1.0f);
        Anm_SetFrame(self->indinAnm[0], self->indinAnm[0]->maxFrame);
        Anm_SetRate(self->indinAnm[1], -1.0f);
        Anm_SetFrame(self->indinAnm[1], self->indinAnm[1]->maxFrame);
        Model_SetAnim(self->model, Anm_GetObj(self->indinAnm[0]));
        Model_SetAnim(self->model, Anm_GetObj(self->indinAnm[1]));
        self->specialPlaying = 1;
    } else {
        return 0;
    }
    return 1;
}

/* 8009F208 size 0x20 proven: tail-calls Anm_IsEnd of second ev_Indin anim */
s32 CScriptChr_IsAppearEnd(CScriptChr *self) {
    if ((s32) self->chrData->hasSpecialAnm != 0) {
        return Anm_IsEnd(self->indinAnm[1]);
    }
    return 0;
}

/* 8009F228 size 0x50 proven: second ev_Indin anim back at frame 0 */
/* Returns 1 when the backwards animation for vanishing has reached frame 0. Characters without a special
 * animation always give 0. */
s32 CScriptChr_IsVanishEnd(CScriptChr *self) {
    if (self->chrData->hasSpecialAnm != 0 && Anm_GetFrame(self->indinAnm[1]) <= 0.0f) {
        return 1;
    }
    return 0;
}
