/* game/race2/story_script_chr__8009E900.c: CScriptChr_OnInit. Belongs to game/race2/story_script_chr.c, kept apart because its declarations differ from its neighbours'. */
/* 8009E900 size 0x284 proven: CScriptChr vtable+08; evc_on, evc_off, ev_Indwait, ev_Indin */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
void *memset(void *dst, s32 value, u32 size);
void *operator_new(u32 size, s32 heap);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_Stop(Anm *anm);
void Anm_SetRate(Anm *anm, f32 rate);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);
s32 Model_SetOutlineIds(void *model, s32 id);

struct AnmNamePair {
    const char *names[2];
};
extern const AnmNamePair sScriptChrIndinAnmNames; /* "ev_Indin" twice, for the kinds 2 and 4 */

#define NEW_ANM(dst, kind, name, loop)                                               \
    {                                                                                \
        void *anm = operator_new(0x28, 1);                                           \
        if (anm != NULL) {                                                           \
            anm = Anm_ctorName(anm, self->res, self->model, (kind), (name), (loop)); \
        }                                                                            \
        (dst) = (Anm *)anm;                                                          \
    }

/* Clears the state of a character and creates its animations. */
s32 CScriptChr_OnInit(CScriptChr *self) {
    self->face = 0;
    self->moving = 0;
    self->highlight = 0;
    self->specialPlaying = 0;
    memset(&self->moveFrom, 0, 0x20);
    memset(self->anm, 0, sizeof(self->anm));
    memset(self->faceVisAnm, 0, sizeof(self->faceVisAnm));
    Model_SetOutlineIds(self->model, 0);

    s32 kinds[3] = {4, 2, 2};
    const char *names[3] = {NULL, "evc_on", "evc_off"};
    const char *name;
    s32 loop;
    s32 i;
    for (i = 0; i < 3; i++) {
        ScriptChrData *data = self->chrData;
        loop = 0;
        if (i == 0) {
            name = (const char *)data->faceAnmName;
            loop = 0;
        } else {
            name = names[i];
        }
        NEW_ANM(self->anm[i], kinds[i], name, loop);
        Anm_Stop(self->anm[i]);
        Anm_SetRate(self->anm[i], 0.0f);
    }
    Model_SetAnim(self->model, Anm_GetObj(self->anm[0]));

    memset(self->indinAnm, 0, sizeof(self->indinAnm));
    self->indwaitAnm = NULL;
    ScriptChrData *data = self->chrData;
    if (data->hasSpecialAnm) {
        for (s32 i = 0; i < 18; i++) {
            if (data->visAnmName[i] != NULL) {
                NEW_ANM(self->faceVisAnm[i], 4, (const char *)data->visAnmName[i], 0);
            }
        }
        s32 inKinds[2] = {2, 4};
        AnmNamePair inNames = sScriptChrIndinAnmNames;
        for (s32 i = 0; i < 2; i++) {
            NEW_ANM(self->indinAnm[i], inKinds[i], inNames.names[i], 0);
        }
        NEW_ANM(self->indwaitAnm, 2, "ev_Indwait", 0);
    }
    return 1;
}
}
#pragma cplusplus reset
